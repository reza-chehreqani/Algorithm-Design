#include <bits/stdc++.h>
using namespace std;

int H, W;
vector<vector<char>> grid;
vector<vector<bool>> visited;

int dx[] = {1, -1, 0, 0};
int dy[] = {0, 0, 1, -1};

int main () {
    cin >> H >> W;
    grid.resize(H, vector<char>(W));
    visited.resize(H, vector<bool>(W, false));
    string line;
    for (int i = 0; i < H; i++) {
        cin >> line;
        for (int j = 0; j < W; j++)
            grid[i][j] = line[j];
    }

    deque<pair<int, int>> dq;
    dq.push_front({0, 0});

    int ans = 1;
    char last = grid[0][0];
    while (!dq.empty()) {
        auto [x, y] = dq.front();
        dq.pop_front();
        visited[x][y] = true;

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if (nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
            if (visited[nx][ny] || grid[nx][ny] == '.') continue;

            if (grid[nx][ny] == grid[x][y])
                dq.push_front({nx, ny});
            else
                dq.push_back({nx, ny});
        }

        if (grid[x][y] != last) {
            ans++;
            last = grid[x][y];
        }
    }

    cout << ans;
}