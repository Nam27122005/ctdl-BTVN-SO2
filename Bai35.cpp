#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Cách 1: Kiểm tra từng số O(n*sqrt(n))
bool isPrime(int num) {
    if (num < 2) return false;
    if (num == 2 || num == 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

void method1(int n, bool printList) {
    int count = 0;
    long long sum = 0; // Dùng long long tránh tràn số với n = 10^6
    vector<int> primes;

    auto start = high_resolution_clock::now();
    for (int i = 2; i <= n; ++i) {
        if (isPrime(i)) {
            count++;
            sum += i;
            if (printList) primes.push_back(i);
        }
    }
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);

    if (printList) {
        for (int p : primes) cout << p << " ";
        cout << "(" << count << " so) ";
    } else {
        cout << "So luong = " << count;
        if (n == 1000000) cout << ", Tong = " << sum;
        cout << " ";
    }
    cout << "[Cach 1: " << duration.count() << " ms]\n";
}

// Cách 2: Sàng Eratosthenes O(n log log n)
void method2(int n, bool printList) {
    auto start = high_resolution_clock::now();
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    
    for (int p = 2; p * p <= n; p++) {
        if (is_prime[p]) {
            for (int i = p * p; i <= n; i += p)
                is_prime[i] = false;
        }
    }

    int count = 0;
    long long sum = 0;
    vector<int> primes;
    for (int p = 2; p <= n; p++) {
        if (is_prime[p]) {
            count++;
            sum += p;
            if (printList) primes.push_back(p);
        }
    }
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);

    if (printList) {
        for (int p : primes) cout << p << " ";
        cout << "(" << count << " so) ";
    } else {
        cout << "So luong = " << count;
        if (n == 1000000) cout << ", Tong = " << sum;
        cout << " ";
    }
    cout << "[SANG: " << duration.count() << " ms]\n";
}

int main() {
    vector<int> tests = {30, 100, 1000, 10000, 100000, 1000000};
    for (int n : tests) {
        cout << "--- Test n = " << n << " ---\n";
        bool printList = (n == 30);
        method1(n, printList);
        method2(n, printList);
        cout << "\n";
    }
    return 0;
}

