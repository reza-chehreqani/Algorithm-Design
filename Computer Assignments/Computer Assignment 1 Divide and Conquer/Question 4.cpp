#include <iostream>

using namespace std;

const long MOD = 1000000007;

struct Mat {
    long a, b, c, d;
};

Mat pow_mat(Mat mat, long long n) {
    if (n == 1)
        return mat;

    Mat res_half = pow_mat(mat, n / 2);
    Mat res = Mat{
        (res_half.a * res_half.a + res_half.b * res_half.c) % MOD,
        (res_half.a * res_half.b + res_half.b * res_half.d) % MOD,
        (res_half.c * res_half.a + res_half.d * res_half.b) % MOD,
        (res_half.c * res_half.b + res_half.d * res_half.d) % MOD
    };
    
    if (n % 2) {
        Mat res_temp = res;
        res.a = (res_temp.a + res_temp.b) % MOD;
        res.b = res_temp.a;
        res.c = (res_temp.c + res_temp.d) % MOD;
        res.d = res_temp.c;
    }

    return res;
}

int main() {
    long long n;
    cin >> n;

    if (n == 0)
        cout << 0;
    else if (n == 1)
        cout << 1;
    else
        cout << pow_mat(Mat{1, 1, 1, 0}, n - 1).a;
}