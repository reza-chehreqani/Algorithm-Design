#include <iostream>
#include <vector>

using namespace std;

int N;

struct Result {
    vector<vector<bool>> A;
    vector<vector<long>> W;

    Result() 
        : A(N, vector<bool>(N, false)), W(N, vector<long>(N)) {}

    Result(const vector<vector<bool>>& a, const vector<vector<long>>& w)
        : A(a), W(w) {}
};

Result pow(const vector<vector<bool>> &A, const vector<vector<long>> &W, long K) {
    if (K == 1)
        return {A, W};

    Result half = pow(A, W, K / 2), res;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            bool set = false;
            for (int k = 0; k < N; k++) {
                if (half.A[i][k] && half.A[k][j]) {
                    res.A[i][j] = true;
                    long sum = half.W[i][k] + half.W[k][j];
                    if (!set || sum > res.W[i][j]) {
                        res.W[i][j] = sum;
                        set = true;
                    }
                }
            }
        }
    }

    if (K % 2) {
        Result tmp = res;
        res = Result();
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                bool set = false;
                for (int k = 0; k < N; k++) {
                    if (tmp.A[i][k] && A[k][j]) {
                        res.A[i][j] = true;
                        long sum = tmp.W[i][k] + W[k][j];
                        if (!set || sum > res.W[i][j]) {
                            res.W[i][j] = sum;
                            set = true;
                        }
                    }
                }
            }
        }
    }

    return res;
}

int main() {
    int M;
    long K;
    cin >> N >> M >> K;
    
    vector<vector<bool>> A(N, std::vector<bool>(N, false));
    vector<vector<long>> W(N, std::vector<long>(N));

    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;
        A[u - 1][v - 1] = true;
        cin >> W[u - 1][v - 1];
    }

    Result res = pow(A, W, K);

    bool set = false;
    long max;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (res.A[i][j]) {
                if (!set || res.W[i][j] > max) {
                    max = res.W[i][j];
                    set = true;
                }
            }
        }
    }

    if (set)
        cout << max;
    else
        cout << "IMPOSSIBLE";
}