#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
#include <list>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <random>
#include <cmath>
#include <string>
#include <iomanip>

int randomInt() {
    static std::mt19937 gen(std::random_device{}());
    static std::uniform_int_distribution<int> dist(-50, 50);
    return dist(gen);
}

void createDataStream(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Error: could not open " << filename << " for writing.\n";
        return;
    }
    for (int i = 0; i < 100; ++i) {
        out << randomInt() << (i < 99 ? " " : "");
    }
    std::cout << "[1.1] File '" << filename << "' created using file streams.\n";
}

void createDataAlgo(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Error: could not open " << filename << " for writing.\n";
        return;
    }
    std::vector<int> temp(100);
    std::generate(temp.begin(), temp.end(), randomInt);
    std::copy(temp.begin(), temp.end(), std::ostream_iterator<int>(out, " "));
    std::cout << "[1.2] File '" << filename << "' created using generate + copy.\n";
}

template <typename Container>
bool loadDataStream(const std::string& filename, Container& container) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "Error: could not open " << filename << " for reading.\n";
        return false;
    }
    container.clear();
    typename Container::value_type val;
    while (in >> val) {
        container.push_back(val);
    }
    return !container.empty();
}

template <typename Container>
bool loadDataAlgo(const std::string& filename, Container& container) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "Error: could not open " << filename << " for reading.\n";
        return false;
    }
    container.clear();
    using T = typename Container::value_type;
    std::copy(std::istream_iterator<T>(in),
              std::istream_iterator<T>(),
              std::back_inserter(container));
    return !container.empty();
}

template <typename Container>
void modify(Container& c, int variant) {
    if (c.empty()) {
        std::cerr << "Container is empty.\n";
        return;
    }

    auto findFirstNeg = [&]() {
        return std::find_if(c.begin(), c.end(), [](double x) { return x < 0; });
    };

    auto findLastNeg = [&]() {
        return std::find_if(c.rbegin(), c.rend(), [](double x) { return x < 0; });
    };

    double sum = std::accumulate(c.begin(), c.end(), 0.0);
    double avg = sum / static_cast<double>(c.size());
    double minVal = *std::min_element(c.begin(), c.end());
    double maxVal = *std::max_element(c.begin(), c.end());

    switch (variant) {
        case 1: {
            double prod = maxVal * c.back();
            if (prod < 0) {
                std::cerr << "Variant 1: max * last is negative (" << prod << "), cannot take sqrt.\n";
                return;
            }
            double add = std::sqrt(prod);
            for (auto& x : c) x += add;
            break;
        }
        case 2: {
            auto itNeg = findFirstNeg();
            if (itNeg == c.end() || c.size() < 50) {
                std::cerr << "Variant 2: missing negative element or fewer than 50 elements.\n";
                return;
            }
            double fiftieth = *std::next(c.begin(), 49);
            double divisor = (*itNeg + fiftieth) / 2.0;
            if (divisor == 0.0) {
                std::cerr << "Variant 2: division by zero.\n";
                return;
            }
            for (auto& x : c) x /= divisor;
            break;
        }
        case 3: {
            for (auto& x : c) x -= maxVal;
            break;
        }
        case 4: {
            for (auto& x : c) x *= minVal;
            break;
        }
        case 5: {
            if (avg == 0.0) {
                std::cerr << "Variant 5: arithmetic mean is 0 (division by zero).\n";
                return;
            }
            for (auto& x : c) {
                if (static_cast<long long>(std::abs(x)) % 2 != 0) x /= avg;
            }
            break;
        }
        case 6: {
            for (auto& x : c) x -= sum;
            break;
        }
        case 7: {
            auto firstNeg = findFirstNeg();
            auto lastNeg = findLastNeg();
            if (firstNeg == c.end() || lastNeg == c.rend()) {
                std::cerr << "Variant 7: no negative elements found.\n";
                return;
            }
            double factor = 2.0 * (*firstNeg + *lastNeg);
            size_t idx = 1;
            for (auto& x : c) {
                if (idx % 3 == 0) x *= factor;
                ++idx;
            }
            break;
        }
        case 8: {
            auto itOdd = std::find_if(c.begin(), c.end(), [](double x) {
                return static_cast<long long>(std::abs(x)) % 2 != 0;
            });
            if (itOdd == c.end()) {
                std::cerr << "Variant 8: no odd elements found.\n";
                return;
            }
            double firstOdd = *itOdd;
            for (auto& x : c) x += firstOdd;
            break;
        }
        case 9: {
            auto firstNeg = findFirstNeg();
            if (firstNeg == c.end()) {
                std::cerr << "Variant 9: no negative elements found.\n";
                return;
            }
            double factor = *firstNeg;
            for (auto& x : c) {
                if (static_cast<long long>(std::abs(x)) % 2 == 0) x *= factor;
            }
            break;
        }
        case 10: {
            auto lastNeg = findLastNeg();
            if (lastNeg == c.rend()) {
                std::cerr << "Variant 10: no negative elements found.\n";
                return;
            }
            double add = *lastNeg / 2.0;
            for (auto& x : c) x += add;
            break;
        }
        case 11: {
            if (maxVal == 0.0) {
                std::cerr << "Variant 11: max is 0 (division by zero).\n";
                return;
            }
            double divisor = maxVal / 2.0;
            for (auto& x : c) x /= divisor;
            break;
        }
        case 12: {
            std::replace(c.begin(), c.end(), 0.0, avg);
            break;
        }
        case 13: {
            double minSq = minVal * minVal;
            for (auto& x : c) {
                if (x > 0) x = minSq;
            }
            break;
        }
        case 14: {
            double negSum = 0.0;
            for (double x : c) {
                if (x < 0) negSum += x;
            }
            double add = negSum / 2.0;
            for (auto& x : c) x += add;
            break;
        }
        case 15: {
            auto absCmp = [](double a, double b) { return std::abs(a) < std::abs(b); };
            double minAbs = *std::min_element(c.begin(), c.end(), absCmp);
            double maxAbs = *std::max_element(c.begin(), c.end(), absCmp);
            double add = (minAbs + maxAbs) / 2.0;
            for (auto& x : c) x += add;
            break;
        }
        case 16: {
            if (minVal == 0.0) {
                std::cerr << "Variant 16: min is 0 (division by zero).\n";
                return;
            }
            for (auto& x : c) x = (x / minVal) + maxVal;
            break;
        }
        default:
            std::cerr << "Invalid variant number (must be 1..16).\n";//like what kind of variant is this
            break;
    }
}

template <typename Container>
void printContainer(const Container& c, size_t limit = 15) {
    std::cout << std::fixed << std::setprecision(2);
    size_t count = 0;
    for (const auto& val : c) {
        std::cout << val << " ";
        if (++count >= limit) {
            std::cout << "... (total " << c.size() << ")";
            break;
        }
    }
    std::cout << "\n";
}

template <typename Container>
void runContainerDemo(const std::string& filename, const std::string& typeName) {
    Container container;
    int loadChoice = 0;
    int variant = 0;

    std::cout << "\n" << typeName << "\n"
              << "1. loadData (2.1: file streams)\n"
              << "2. loadData (2.2: stream iterators + copy)\n"
              << "Select load method: ";
    std::cin >> loadChoice;

    bool ok = (loadChoice == 1)
                  ? loadDataStream(filename, container)
                  : loadDataAlgo(filename, container);
    if (!ok) return;

    std::cout << "Loaded:   ";
    printContainer(container);

    std::cout << "Enter modify() variant (1-16): ";
    std::cin >> variant;

    modify(container, variant);

    std::cout << "Modified: ";
    printContainer(container);
}

int main() {
    const std::string filename = "data.txt";
    int choice = -1;
//I guess bro
    while (choice != 0) {
        std::cout << "\nSequence Containers\n"
                  << "1. createData (1.1: file streams)\n"
                  << "2. createData (1.2: std::generate + std::copy)\n"
                  << "3. Run with std::vector\n"
                  << "4. Run with std::deque\n"
                  << "5. Run with std::list\n"
                  << "0. Exit\n"
                  << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: createDataStream(filename); break;
            case 2: createDataAlgo(filename); break;
            case 3: runContainerDemo<std::vector<double>>(filename, "std::vector"); break;
            case 4: runContainerDemo<std::deque<double>>(filename, "std::deque"); break;
            case 5: runContainerDemo<std::list<double>>(filename, "std::list"); break;
            case 0: std::cout << "Exiting.\n"; break;
            default: std::cout << "Invalid choice.\n"; break;
        }
    }

    return 0;
}
