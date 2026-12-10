#include <bits/stdc++.h>
#include <cassert>

#include "lib/network/matching.h"

#define all(x) (x).begin(), (x).end()

using namespace std;

inline int nxt() {
	int x;
	cin >> x;
	return x;
}

vector<int> read_ints() {
	vector<int> res;
	int x;
	while (cin >> x) {
		res.push_back(x);
	}
	return res;
}

vector<int> read_ints(const string& s) {
	stringstream sstr(s);
	vector<int> res;
	int x;
	while (sstr >> x) {
		res.push_back(x);
	}
	return res;
}

string read_line() {
	string s;
	getline(cin, s);
	return s;
}

vector<string> read_lines() {
	vector<string> res;
	string s;
	while (getline(cin, s)) {
		res.push_back(s);
	}
	return res;
}

int f(span<string> a) {
	const int n = a.size();
	const int m = a[0].size();
	vector<vector<int>> idx(n, vector<int>(m, -1));

	int cnt_r = 0, cnt_s = 0;
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			if (a[i][j] == '@') {
				idx[i][j] = cnt_r++;
			} else if (a[i][j] == 'S') {
				idx[i][j] = cnt_s++;
			}
		}
	}

	auto f = [&](int sx, int sy) {
		vector<vector<int>> d(n, vector<int>(m, INT_MAX / cnt_r));
		d[sx][sy] = 0;
		vector<pair<int, int>> q = {{sx, sy}};
		for (int i = 0; i < (int)q.size(); ++i) {
			auto [x, y] = q[i];
			for (int dx = -1; dx <= 1; ++dx) {
				for (int dy = -1; dy <= 1; ++dy) {
					if (abs(dx) + abs(dy) != 1) {
						continue;
					}
					const int nx = x + dx, ny = y + dy;
					if (clamp(nx, 0, n - 1) != nx || clamp(ny, 0, m - 1) != ny || a[nx][ny] == '#') {
						continue;
					}
					if (d[nx][ny] < d[x][y]) {
						continue;
					}
					d[nx][ny] = d[x][y] + 1;
					q.push_back({nx, ny});
				}
			}
		}
		vector<int> res(cnt_s);
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j < m; ++j) {
				if (a[i][j] == 'S') {
					res[idx[i][j]] = d[i][j];
				}
			}
		}
		return res;
	};
	vector<vector<int>> dd;
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			if (a[i][j] == '@') {
				dd.push_back(f(i, j));
			}
		}
	}

	assert(cnt_r == cnt_s);
	auto match = hungarian(dd);
	int ans = 0;
	for (int i = 0; i < cnt_r; ++i) {
		ans += dd[i][match[i]];
	}
	return ans;
}

int main() {
	auto maze = read_lines();
	maze.push_back("");
	long long ans = 1;
	for (int i = 0; i < (int)maze.size(); ++i) {
		if (maze[i].empty()) {
			continue;
		}
		int j = i;
		while (!maze[j].empty()) {
			++j;
		}
		ans *= f({maze.begin() + i, maze.begin() + j});
		i = j;
	}
	cout << ans << "\n";

	return 0;
}
