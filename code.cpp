#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1e9;

int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};

struct Point {
    int r, c;
};

void bfs(int m, int n, const vector<vector<int>>& grid, int startR, int startC, vector<vector<int>>& dist) {
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            dist[i][j] = INF;
        }
    }
    if (startR == -1) return;

    queue<Point> q;
    dist[startR][startC] = 0;
    q.push({startR, startC});

    while (!q.empty()) {
        Point curr = q.front();
        q.pop();

        for (int i = 0; i < 4; ++i) {
            int nr = curr.r + dx[i];
            int nc = curr.c + dy[i];

            if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] != 1) {
                if (dist[nr][nc] == INF) {
                    dist[nr][nc] = dist[curr.r][curr.c] + 1;
                    q.push({nr, nc});
                }
            }
        }
    }
}

int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<int>> grid(m, vector<int>(n));
    int startR = -1, startC = -1;
    int homeR = -1, homeC = -1;
    vector<Point> shops;

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> grid[i][j];
            if (grid[i][j] == 2) {
                startR = i;
                startC = j;
            } else if (grid[i][j] == 3) {
                homeR = i;
                homeC = j;
            } else if (grid[i][j] == 4) {
                shops.push_back({i, j});
            }
        }
    }

    vector<vector<int>> distStart(m, vector<int>(n));
    vector<vector<int>> distHome(m, vector<int>(n));

    bfs(m, n, grid, startR, startC, distStart);
    bfs(m, n, grid, homeR, homeC, distHome);

    int minTotalDist = INF;
    for (const auto& shop : shops) {
        if (distStart[shop.r][shop.c] != INF && distHome[shop.r][shop.c] != INF) {
            minTotalDist = min(minTotalDist, distStart[shop.r][shop.c] + distHome[shop.r][shop.c]);
        }
    }

    if (minTotalDist == INF) {
        // According to problem, we should find a path. If none, maybe output -1 or something?
        // The problem doesn't specify what to output if no path exists.
        // Let's assume there is always a path or output some large value.
        // Usually it's -1. Let's re-read.
        // It says "find the shortest path".
        cout << -1 << endl;
    } else {
        cout << minTotalDist << endl;
    }

    return 0;
}
