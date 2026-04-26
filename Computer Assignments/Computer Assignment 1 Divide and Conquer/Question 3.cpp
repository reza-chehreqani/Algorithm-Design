#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct ret {
    long max;
    long rmax;
    long lmax;
    long sum;
};

ret solve(vector<long> A) {
    long n = A.size();
    if (n == 1) {
        long max = (A[0] > 0) ? A[0] : 0;
        return ret{max, max, max, A[0]};
    }

    long l = n / 2, r = (n + 1) / 2;
    vector<long> left(l), right(r);
    for (long i = 0; i < l; i++)
        left[i] = A[i];
    for (long i = 0; i < r; i++)
        right[i] = A[l + i];

    ret lret = solve(left), rret = solve(right), ret;

    ret.max = max({lret.max, rret.max, lret.rmax + rret.lmax});
    ret.rmax = max(rret.rmax, lret.rmax + rret.sum);
    ret.lmax = max(lret.lmax, rret.lmax + lret.sum);
    ret.sum = lret.sum + rret.sum;

    return ret;
}

int main() {
    long n;
    cin >> n;
    vector<long> A(n);
    for (auto &a : A)
        cin >> a;

    cout << solve(A).max;
}