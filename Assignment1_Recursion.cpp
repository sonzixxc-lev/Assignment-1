#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

using ull = unsigned long long;
long long task1Calls = 0, maxCalls = 0, naiveCalls = 0, fastCalls = 0;
long long gCalls = 0, mysteryCalls = 0, hanoiCalls = 0, variantCalls = 0;

// TASK 1: Sum of digits in base b
ull sumDigitsBase(ull n, unsigned int base) {
    ++task1Calls;
    if (n == 0) return 0;
    return (n % base) + sumDigitsBase(n / base, base);
}

// TASK 2: Read an array recursively and find its maximum recursively
void readArray(vector<long long>& a, int index) {
    if (index == static_cast<int>(a.size())) return;
    cin >> a[index];
    readArray(a, index + 1);
}

long long maximumRecursive(const vector<long long>& a, int n) {
    ++maxCalls;
    if (n == 1) return a[0];
    return max(a[n - 1], maximumRecursive(a, n - 1));
}

// TASK 3: a^n mod m, naive recursive method
long long powerModNaive(long long a, unsigned long long n, long long m) {
    ++naiveCalls;
    if (n == 0) return 1 % m;
    return static_cast<long long>((__int128)(a % m) *
           powerModNaive(a, n - 1, m) % m);
}

// TASK 3: a^n mod m, fast exponentiation
long long powerModFast(long long a, unsigned long long n, long long m) {
    ++fastCalls;
    if (n == 0) return 1 % m;
    long long half = powerModFast(a, n / 2, m);
    long long result = static_cast<long long>((__int128)half * half % m);
    if (n % 2 == 1)
        result = static_cast<long long>((__int128)result * (a % m) % m);
    return result;
}

// TASK 4: Fibonacci-like recurrence, without storing previous results
long long G(int n, long long p, long long q) {
    ++gCalls;
    if (n == 0) return p;
    if (n == 1) return q;
    return G(n - 1, p, q) + G(n - 2, p, q);
}

// TASK 5: Mystery function with a call counter
void mystery(int n) {
    ++mysteryCalls;
    if (n <= 0) return;
    cout << n << " ";
    mystery(n - 2);
    cout << n << " ";
}

// TASK 6: Tower of Hanoi
void hanoi(int n, char from, char auxiliary, char to) {
    ++hanoiCalls;
    if (n == 0) return;
    hanoi(n - 1, from, to, auxiliary);
    cout << "Move disk " << n << ": " << from << " -> " << to << '\n';
    hanoi(n - 1, auxiliary, from, to);
}

// TASK 7, variant 9: strings over {a,b} with no adjacent "bb"
void generateNoBB(int remaining, bool previousWasB, string current) {
    ++variantCalls;
    if (remaining == 0) {
        cout << current << '\n';
        return;
    }
    generateNoBB(remaining - 1, false, current + "a");
    if (!previousWasB)
        generateNoBB(remaining - 1, true, current + "b");
}

int main() {
    const ull x = 2049; // last four digits of the barcode
    const int v = 9;    // last digit of the barcode
    int task;

    cout << "Assignment 1: Recursion\n";
    cout << "Student parameters: x = " << x << ", v = " << v << "\n";
    cout << "Choose task (1-7): ";
    if (!(cin >> task)) return 0;

    if (task == 1) {
        task1Calls = 0;
        cout << "Sum of digits of " << x << " in base 10 = "
             << sumDigitsBase(x, 10) << "\n";
        cout << "Recursive calls (base 10): " << task1Calls << "\n";
        task1Calls = 0;
        cout << "Sum of digits of " << x << " in base 2 = "
             << sumDigitsBase(x, 2) << "\n";
        cout << "Recursive calls (base 2): " << task1Calls << "\n";
    }
    else if (task == 2) {
        int n;
        cout << "Enter array size (positive): ";
        cin >> n;
        if (n <= 0) {
            cout << "Array size must be positive.\n";
            return 0;
        }
        vector<long long> a(n);
        cout << "Enter " << n << " integers: ";
        readArray(a, 0);
        maxCalls = 0;
        cout << "Maximum = " << maximumRecursive(a, n) << "\n";
        cout << "Recursive calls: " << maxCalls << "\n";
    }
    else if (task == 3) {
        cout << "3^" << x << " mod 1000 = "
             << powerModFast(3, x, 1000) << "\n";
        const int tests[] = {10, 100, 1000};
        cout << "n | naive calls | fast calls\n";
        // The three test values are handled explicitly; no loop is needed.
        naiveCalls = fastCalls = 0;
        powerModNaive(3, 10, 1000); powerModFast(3, 10, 1000);
        cout << "10 | " << naiveCalls << " | " << fastCalls << "\n";
        naiveCalls = fastCalls = 0;
        powerModNaive(3, 100, 1000); powerModFast(3, 100, 1000);
        cout << "100 | " << naiveCalls << " | " << fastCalls << "\n";
        naiveCalls = fastCalls = 0;
        powerModNaive(3, 1000, 1000); powerModFast(3, 1000, 1000);
        cout << "1000 | " << naiveCalls << " | " << fastCalls << "\n";
        cout << "For n = 1,000,000, the naive method needs about one million "
                "nested calls and may exceed the call stack.\n";
    }
    else if (task == 4) {
        long long p, q;
        int userN;
        cout << "Enter p, q, n: ";
        cin >> p >> q >> userN;
        if (userN < 0) {
            cout << "n must be non-negative.\\n";
            return 0;
        }
        gCalls = 0;
        cout << "Your G(n) = " << G(userN, p, q)
             << " (calls: " << gCalls << ")\\n";
        gCalls = 0;
        cout << "G(20), p=0, q=1: " << G(20, 0, 1)
             << " (calls: " << gCalls << ")\n";
        gCalls = 0;
        cout << "G(20), p=2, q=5: " << G(20, 2, 5)
             << " (calls: " << gCalls << ")\n";
        cout << "n | calls\n";
        gCalls = 0; G(5, 0, 1); cout << "5 | " << gCalls << "\n";
        gCalls = 0; G(10, 0, 1); cout << "10 | " << gCalls << "\n";
        gCalls = 0; G(15, 0, 1); cout << "15 | " << gCalls << "\n";
        gCalls = 0; G(20, 0, 1); cout << "20 | " << gCalls << "\n";
    }
    else if (task == 5) {
        cout << "Task 1 call chain for x in base 10: 2049 -> 204 -> 20 -> 2 -> 0\n";
        cout << "mystery(v + 3) = mystery(" << v + 3 << "): ";
        mysteryCalls = 0;
        mystery(v + 3);
        cout << "\nCalls: " << mysteryCalls << "\n";
    }
    else if (task == 6) {
        cout << "Tower of Hanoi for n=4:\n";
        hanoiCalls = 0;
        hanoi(4, 'A', 'B', 'C');
        cout << "Total moves for n=4: 15\n";
        cout << "n | moves\n1 | 1\n2 | 3\n3 | 7\n4 | 15\n5 | 31\n6 | 63\n";
        cout << "Formula: 2^n - 1. For n=10, disk 3 moves 128 times.\n";
        cout << "Recursive function calls for n=4 (including n=0 calls): "
             << hanoiCalls << "\n";
    }
    else if (task == 7) {
        cout << "Variant 9: all strings of length n over {a,b} without 'bb'.\n";
        cout << "Enter three non-negative values of n, one at a time.\n";
        int n1, n2, n3;
        cout << "First n: "; cin >> n1;
        if (n1 < 0) { cout << "n must be non-negative.\n"; return 0; }
        variantCalls = 0; generateNoBB(n1, false, "");
        cout << "Calls for n=" << n1 << ": " << variantCalls << "\n";
        cout << "Second n: "; cin >> n2;
        if (n2 < 0) { cout << "n must be non-negative.\n"; return 0; }
        variantCalls = 0; generateNoBB(n2, false, "");
        cout << "Calls for n=" << n2 << ": " << variantCalls << "\n";
        cout << "Third n: "; cin >> n3;
        if (n3 < 0) { cout << "n must be non-negative.\n"; return 0; }
        variantCalls = 0; generateNoBB(n3, false, "");
        cout << "Calls for n=" << n3 << ": " << variantCalls << "\n";
    }
    else {
        cout << "Please choose a task from 1 to 7.\n";
    }
    return 0;
}
