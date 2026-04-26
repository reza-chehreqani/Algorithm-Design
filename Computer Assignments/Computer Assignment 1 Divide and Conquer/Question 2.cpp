#include <iostream>
#include <vector>

using namespace std;

long long ans = 0;

void merge_sort(vector<long> &A) {
    int n = A.size();
    if (n == 1)
        return;
    
    int l = n / 2, r = (n + 1) / 2;
    vector<long> left(l), right(r);
    for (int i = 0; i < l; i++)
        left[i] = A[i];
    for (int i = 0; i < r; i++)
        right[i] = A[l + i];

    merge_sort(left);
    merge_sort(right);

    int lp = 0, rp = 0;
    for (int i = 0; i < n; i++)
        if (lp == l)
            A[i] = right[rp++];
        else if (rp == r)
            A[i] = left[lp++];
        else if (left[lp] > right[rp]) {
            A[i] = right[rp++];
            ans += l - lp;
        } else
            A[i] = left[lp++];        
}

int main() {
    int n;
    cin >> n;
    vector<long> A(n);
    for (auto &a : A)
        cin >> a;

    merge_sort(A);
    cout << ans;
}