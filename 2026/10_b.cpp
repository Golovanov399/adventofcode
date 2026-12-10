#include <bits/stdc++.h>
#include <cassert>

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
	
	vector<int> cur;
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			if (a[i][j] == '@') {
				cur.push_back(i * m + j);
			}
		}
	}

	vector<vector<int>> dist_to_shelter(n, vector<int>(m, -1));
	{
		vector<pair<int, int>> q;
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j < m; ++j) {
				if (a[i][j] == 'S') {
					q.push_back({i, j});
					dist_to_shelter[i][j] = 0;
				}
			}
		}
		for (int i = 0; i < (int)q.size(); ++i) {
			auto [x, y] = q[i];
			for (int dx = -1; dx <= 1; ++dx) {
				for (int dy = -1; dy <= 1; ++dy) {
					if (abs(dx) + abs(dy) != 1) {
						continue;
					}
					int nx = x + dx, ny = y + dy;
					if (clamp(nx, 0, n - 1) == nx && clamp(ny, 0, m - 1) == ny && a[nx][ny] != '#' && dist_to_shelter[nx][ny] == -1) {
						dist_to_shelter[nx][ny] = dist_to_shelter[x][y] + 1;
						q.push_back({nx, ny});
					}
				}
			}
		}
	}

	cerr << "doing " << cur.size() << "\n";
	vector<vector<int>> moves(n * m);
	for (int x = 0; x < n; ++x) {
		for (int y = 0; y < m; ++y) {
			for (int dx = -1; dx <= 1; ++dx) {
				for (int dy = -1; dy <= 1; ++dy) {
					if (abs(dx) + abs(dy) != 1) {
						continue;
					}
					int nx = x + dx, ny = y + dy;
					if (clamp(nx, 0, n - 1) == nx && clamp(ny, 0, m - 1) == ny && a[nx][ny] != '#') {
						moves[x * m + y].push_back(nx * m + ny);
					} else {
						moves[x * m + y].push_back(x * m + y);
					}
				}
			}
		}
	}

	int res = 1e9;
	auto score = [&](const vector<int>& pos) {
		int mx = 0;
		int sm = 0;
		for (int xy : pos) {
			mx = max(mx, dist_to_shelter[xy / m][xy % m]);
			sm += dist_to_shelter[xy / m][xy % m];
		}
		return make_pair(mx, sm);
	};
	map<vector<int>, int> M;
	auto a_star = [&](auto rec, int cur_sc, vector<int> pos) -> void {
		if (auto it = M.find(pos); it != M.end() && it->second <= cur_sc) {
			return;
		}
		M[pos] = cur_sc;
		const auto scm = score(pos).first;
		if (cur_sc + scm >= res) {
			return;
		}
		if (scm == 0) {
			res = cur_sc;
			return;
		}
		array<tuple<int, int, vector<int>>, 4> order;
		for (int i = 0; i < 4; ++i) {
			auto npos = pos;
			for (int& x : npos) {
				x = moves[x][i];
			}
			order[i] = {score(npos).second, i, npos};
		}
		sort(all(order));
		for ([[maybe_unused]] const auto& [i, _, npos] : order) {
			rec(rec, cur_sc + 1, npos);
		}
	};
	a_star(a_star, 0, cur);
	return res;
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
