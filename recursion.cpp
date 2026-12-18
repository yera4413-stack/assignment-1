#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <stdexcept>
#include <type_traits>

using namespace std;

unsigned long long calls = 0;

bool read_array(vector<long long>& a, size_t i) {
    ++calls;
    if (i == a.size()) return true;
    if (!(cin >> a[i])) return false;
    return read_array(a, i + 1);
}

constexpr long long digit_sum(long long n, int base) {
    if (!is_constant_evaluated()) ++calls;
    if (n < base) return n;
    return n % base + digit_sum(n / base, base);
}

constexpr long long array_max(const vector<long long>& a, size_t i) {
    if (!is_constant_evaluated()) ++calls;
    if (a.empty()) throw invalid_argument("Array must not be empty.");
    if (i == a.size() - 1) return a[i];
    long long rest = array_max(a, i + 1);
    return a[i] > rest ? a[i] : rest;
}

// a is normalized to 0 <= a < m. With int m, products fit in long long.
constexpr long long power_slow(long long a, int n, int m) {
    if (!is_constant_evaluated()) ++calls;
    if (n == 0) return 1 % m;
    return (a * power_slow(a, n - 1, m)) % m;
}

constexpr long long power_fast(long long a, int n, int m) {
    if (!is_constant_evaluated()) ++calls;
    if (n == 0) return 1 % m;
    long long half = power_fast(a, n / 2, m);
    long long result = (half * half) % m;
    return n % 2 ? (result * a) % m : result;
}

constexpr long long sequence(int n, long long p, long long q) {
    if (!is_constant_evaluated()) ++calls;
    if (n == 0) return p;
    if (n == 1) return q;
    long long a = sequence(n - 1, p, q);
    long long b = sequence(n - 2, p, q);
    if ((b > 0 && a > numeric_limits<long long>::max() - b) ||
        (b < 0 && a < numeric_limits<long long>::min() - b))
        throw overflow_error("Sequence exceeds integer range.");
    return a + b;
}

constexpr unsigned long long hanoi(int n, char source, char spare, char target) {
    if (!is_constant_evaluated()) ++calls;
    if (n == 0) return 0;
    unsigned long long moves = hanoi(n - 1, source, target, spare);
    if (!is_constant_evaluated())
        cout << "disk " << n << ": " << source << " -> " << target << '\n';
    ++moves;
    moves += hanoi(n - 1, spare, source, target);
    return moves;
}

constexpr unsigned long long strings_without_bb(int n, const string& prefix) {
    if (!is_constant_evaluated()) ++calls;
    if (n == 0) {
        if (!is_constant_evaluated()) cout << prefix << '\n';
        return 1;
    }
    unsigned long long count = strings_without_bb(n - 1, prefix + "a");
    if (prefix.empty() || prefix.back() != 'b')
        count += strings_without_bb(n - 1, prefix + "b");
    return count;
}

// The entry point handles input and output. The solution functions are recursive.
int main() {
    cout << "Tasks: 1 digits, 2 max, 3 powers, 4 sequence, "
            "5 manual trace, 6 Hanoi, 7 strings\nTask: ";
    int task;
    if (!(cin >> task)) return 1;
    try {
        if (task == 1) {
            long long n;
            int base;
            cout << "n base: ";
            if (!(cin >> n >> base) || n < 0 || base < 2) return 1;
            cout << "sum: " << digit_sum(n, base) << "\ncalls: " << calls << '\n';
        } else if (task == 2) {
            size_t n;
            cout << "Array size: ";
            if (!(cin >> n) || n == 0 || n > 10000) return 1;
            vector<long long> a(n);
            cout << "Array elements: ";
            if (!read_array(a, 0)) return 1;
            calls = 0;
            cout << "max: " << array_max(a, 0) << "\ncalls: " << calls << '\n';
        } else if (task == 3) {
            long long a;
            int n, m;
            cout << "a n m: ";
            if (!(cin >> a >> n >> m) || n < 0 || m <= 0) return 1;
            a = (a % m + m) % m;
            if (n <= 1000) {
                cout << "slow: " << power_slow(a, n, m) << " calls: " << calls << '\n';
            } else {
                cout << "slow: skipped to protect the stack\n";
            }
            calls = 0;
            cout << "fast: " << power_fast(a, n, m) << " calls: " << calls << '\n';
        } else if (task == 4) {
            long long p, q;
            int n;
            cout << "p q n: ";
            if (!(cin >> p >> q >> n) || n < 0) return 1;
            cout << "G(n): " << sequence(n, p, q) << " calls: " << calls << '\n';
        } else if (task == 5) {
            cout << "Manual trace for v + 3 = 12: "
                    "12 10 8 6 4 2 2 4 6 8 10 12\n";
        } else if (task == 6) {
            int n;
            cout << "Disks: ";
            if (!(cin >> n) || n < 0 || n > 63) return 1;
            unsigned long long moves = hanoi(n, 'A', 'B', 'C');
            cout << "moves: " << moves << " calls: " << calls << '\n';
        } else if (task == 7) {
            int n;
            cout << "Length: ";
            if (!(cin >> n) || n < 0) return 1;
            unsigned long long count = strings_without_bb(n, "");
            cout << "strings: " << count << " calls: " << calls << '\n';
        } else {
            cout << "Unknown task.\n";
            return 1;
        }
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
