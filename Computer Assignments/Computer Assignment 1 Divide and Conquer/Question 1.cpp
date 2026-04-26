#include <iostream>

using namespace std;

const long long MOD = 1000000007;

long long pow(long long a, long long n) {
    if (n == 0)
        return 1;

    long long res = pow(a, n / 2);
    res = (res * res) % MOD;
    if (n % 2)
        res = (res * a) % MOD;
    return res;
}

int main() {
    long long a, n;
    cin >> a >> n;
    cout << pow(a, n);
}