#include <iostream>

using namespace std;

int main() {
    long n;
    cin >> n;

    if (n) {
        int a[] = {6, 8, 4, 2};
        cout << a[n % 4];
    } else
        cout << 1;
}