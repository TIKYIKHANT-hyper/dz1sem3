#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <iomanip>
#include <cstring>
#include <cstdio>

struct BankAccount {
    int accountNumber;
    int accountCode;
    char ownerSurname[64];
    double balance;
    char openDate[16];      
    double annualRate;      
};

struct AccountIndex {
    std::map<int, std::streampos> byNumber;
    std::multimap<int, std::streampos> byCode;
    std::multimap<std::string, std::streampos> byOwner;

    void clear() {
        byNumber.clear();
        byCode.clear();
        byOwner.clear();
    }
};

void buildIndex(const std::string& filename, AccountIndex& index) {
    index.clear();
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;

    BankAccount rec{};
    while (true) {
        std::streampos pos = in.tellg();
        if (!in.read(reinterpret_cast<char*>(&rec), sizeof(BankAccount))) {
            break;
        }
        index.byNumber[rec.accountNumber] = pos;
        index.byCode.emplace(rec.accountCode, pos);
        index.byOwner.emplace(std::string(rec.ownerSurname), pos);
    }
}

BankAccount inputAccount() {
    BankAccount rec{};
    std::cout << "Account number (int): ";
    std::cin >> rec.accountNumber;

    std::cout << "Account code (int): ";
    std::cin >> rec.accountCode;

    std::cout << "Owner surname: ";
    std::string surname;
    std::cin >> surname;
    std::strncpy(rec.ownerSurname, surname.c_str(), sizeof(rec.ownerSurname) - 1);
    rec.ownerSurname[sizeof(rec.ownerSurname) - 1] = '\0';

    std::cout << "Balance: ";
    std::cin >> rec.balance;

    std::cout << "Open date (YYYY-MM-DD): ";
    std::string date;
    std::cin >> date;
    std::strncpy(rec.openDate, date.c_str(), sizeof(rec.openDate) - 1);
    rec.openDate[sizeof(rec.openDate) - 1] = '\0';

    std::cout << "Annual interest rate (%): ";
    std::cin >> rec.annualRate;

    return rec;
}

void printAccount(const BankAccount& rec) {
    std::cout << std::left
              << std::setw(10) << rec.accountNumber
              << std::setw(10) << rec.accountCode
              << std::setw(20) << rec.ownerSurname
              << std::setw(14) << std::fixed << std::setprecision(2) << rec.balance
              << std::setw(14) << rec.openDate
              << std::setw(8)  << rec.annualRate << "%\n";
}

void addRecords(const std::string& filename, AccountIndex& index) {
    int count = 0;
    std::cout << "How many records to add? ";
    std::cin >> count;

    std::ofstream out(filename, std::ios::binary | std::ios::app);
    if (!out) {
        std::cerr << "Error opening binary file for appending.\n";
        return;
    }

    for (int i = 0; i < count; ++i) {
        std::cout << "\n--- Record " << (i + 1) << " ---\n";
        BankAccount rec = inputAccount();
        out.write(reinterpret_cast<const char*>(&rec), sizeof(BankAccount));
    }
    out.close();

    buildIndex(filename, index);
    std::cout << "Records saved and index updated.\n";
}

void deleteRecord(const std::string& filename, AccountIndex& index) {
    int targetNumber = 0;
    std::cout << "Enter account number to delete: ";
    std::cin >> targetNumber;

    if (index.byNumber.find(targetNumber) == index.byNumber.end()) {
        std::cout << "Account number " << targetNumber << " not found.\n";
        return;
    }

    const std::string tempFile = filename + ".tmp";
    std::ifstream in(filename, std::ios::binary);
    std::ofstream out(tempFile, std::ios::binary);
    if (!in || !out) {
        std::cerr << "Error opening files for rewrite.\n";
        return;
    }

    BankAccount rec{};
    while (in.read(reinterpret_cast<char*>(&rec), sizeof(BankAccount))) {
        if (rec.accountNumber != targetNumber) {
            out.write(reinterpret_cast<const char*>(&rec), sizeof(BankAccount));
        }
    }
    in.close();
    out.close();

    std::remove(filename.c_str());
    std::rename(tempFile.c_str(), filename.c_str());
    buildIndex(filename, index);
    std::cout << "Record deleted.\n";
}
// replaceRocord in logic , humm
void replaceRecord(const std::string& filename, AccountIndex& index) {
    int targetNumber = 0;
    std::cout << "Enter account number to replace: ";
    std::cin >> targetNumber;

    if (index.byNumber.find(targetNumber) == index.byNumber.end()) {
        std::cout << "Account number " << targetNumber << " not found.\n";
        return;
    }

    std::cout << "Enter new data for the record:\n";
    BankAccount replacement = inputAccount();

    const std::string tempFile = filename + ".tmp";
    std::ifstream in(filename, std::ios::binary);
    std::ofstream out(tempFile, std::ios::binary);
    if (!in || !out) {
        std::cerr << "Error opening files for rewrite.\n";
        return;
    }

    BankAccount rec{};
    while (in.read(reinterpret_cast<char*>(&rec), sizeof(BankAccount))) {
        if (rec.accountNumber == targetNumber) {
            out.write(reinterpret_cast<const char*>(&replacement), sizeof(BankAccount));
        } else {
            out.write(reinterpret_cast<const char*>(&rec), sizeof(BankAccount));
        }
    }
    in.close();
    out.close();

    std::remove(filename.c_str());
    std::rename(tempFile.c_str(), filename.c_str());
    buildIndex(filename, index);
    std::cout << "Record replaced.\n";
}

void saveSearchResults(const std::string& srcFile,
                       const std::vector<std::streampos>& offsets,
                       const std::string& outFile) {
    if (offsets.empty()) {
        std::cout << "No matching records found.\n";
        return;
    }

    std::ifstream in(srcFile, std::ios::binary);
    std::ofstream out(outFile, std::ios::binary);
    if (!in || !out) {
        std::cerr << "Error opening files for search export.\n";
        return;
    }

    std::cout << "\nMatching records (" << offsets.size() << "):\n";
    BankAccount rec{};
    for (std::streampos pos : offsets) {
        in.seekg(pos);
        if (in.read(reinterpret_cast<char*>(&rec), sizeof(BankAccount))) {
            printAccount(rec);
            out.write(reinterpret_cast<const char*>(&rec), sizeof(BankAccount));
        }
    }
    std::cout << "Saved matching records to '" << outFile << "'.\n";
}

void searchRecords(const std::string& filename, const AccountIndex& index) {
    int mode = 0;
    std::cout << "\nSearch by:\n"
              << "1. Account number\n"
              << "2. Account code\n"
              << "3. Owner surname\n"
              << "Choice: ";
    std::cin >> mode;

    std::vector<std::streampos> offsets;
    if (mode == 1) {
        int num = 0;
        std::cout << "Account number: ";
        std::cin >> num;
        auto it = index.byNumber.find(num);
        if (it != index.byNumber.end()) {
            offsets.push_back(it->second);
        }
    } else if (mode == 2) {
        int code = 0;
        std::cout << "Account code: ";
        std::cin >> code;
        auto range = index.byCode.equal_range(code);
        for (auto it = range.first; it != range.second; ++it) {
            offsets.push_back(it->second);
        }
    } else if (mode == 3) {
        std::string surname;
        std::cout << "Owner surname: ";
        std::cin >> surname;
        auto range = index.byOwner.equal_range(surname);
        for (auto it = range.first; it != range.second; ++it) {
            offsets.push_back(it->second);
        }
    } else {
        std::cout << "Invalid search option.\n";
        return;
    }

    saveSearchResults(filename, offsets, "search_results.bin");
}

void exportReport(const std::string& binFile, const std::string& txtFile) {
    std::ifstream in(binFile, std::ios::binary);
    std::ofstream out(txtFile);
    if (!in || !out) {
        std::cerr << "Error opening files for report generation.\n";
        return;
    }

    out << "                         BANK ACCOUNTS STATEMENT                                \n";
    out << std::left
        << std::setw(10) << "AccNum"
        << std::setw(10) << "Code"
        << std::setw(20) << "Owner"
        << std::setw(14) << "Balance"
        << std::setw(14) << "Open Date"
        << std::setw(8)  << "Rate(%)\n";

    BankAccount rec{};
    int totalCount = 0;
    double totalBalance = 0.0;

    while (in.read(reinterpret_cast<char*>(&rec), sizeof(BankAccount))) {
        out << std::left
            << std::setw(10) << rec.accountNumber
            << std::setw(10) << rec.accountCode
            << std::setw(20) << rec.ownerSurname
            << std::setw(14) << std::fixed << std::setprecision(2) << rec.balance
            << std::setw(14) << rec.openDate
            << std::setw(8)  << rec.annualRate << "\n";
        ++totalCount;
        totalBalance += rec.balance;
    }

    out << "TOTALS: Accounts = " << totalCount
        << " | Total Balance = " << std::fixed << std::setprecision(2) << totalBalance << "\n";

    std::cout << "Report exported to '" << txtFile << "'.\n";
}

int main() {
    const std::string binFile = "accounts.bin";
    const std::string reportFile = "report.txt";
    AccountIndex index;
    buildIndex(binFile, index);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\nAssociative Containers\n"
                  << "1. Add / Append records to binary file\n"
                  << "2. Delete record (by account number)\n"
                  << "3. Replace record (by account number)\n"
                  << "4. Search (via map/multimap index) & save to new file\n"
                  << "5. Export binary file to text report with totals\n"
                  << "0. Exit\n"
                  << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: addRecords(binFile, index); break;
            case 2: deleteRecord(binFile, index); break;
            case 3: replaceRecord(binFile, index); break;
            case 4: searchRecords(binFile, index); break;
            case 5: exportReport(binFile, reportFile); break;
            case 0: std::cout << "Exiting.\n"; break;
            default: std::cout << "Invalid choice.\n"; break;
        }
    }
    return 0;
}
