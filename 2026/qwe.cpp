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

inline int c2m(char c) {
	if (c == 'J') {
		return 9;
	} else if (c == 'L') {
		return 3;
	} else if (c == '|') {
		return 5;
	} else if (c == '-') {
		return 10;
	} else if (c == '7') {
		return 12;
	} else if (c == 'F') {
		return 6;
	} else {
		assert(false);
	}
}

inline int c2cost(char c) {
	if (c == '|') {
		return 2;
	} else if (c == '-') {
		return 3;
	} else if (c == 'F') {
		return 5;
	} else if (c == '7') {
		return 7;
	} else if (c == 'L') {
		return 11;
	} else if (c == 'J') {
		return 13;
	} else {
		return 0;
	}
}

struct Dsu {
	int n;
	vector<int> p, sz;

	Dsu(int _n): n(_n), p(_n), sz(_n, 1) {
		iota(all(p), 0);
	}

	int get(int v) {
		return v == p[v] ? v : p[v] = get(p[v]);
	}

	bool merge(int u, int v) {
		u = get(u), v = get(v);
		if (u == v) {
			return false;
		}
		if (sz[u] < sz[v]) {
			swap(u, v);
		}
		p[v] = u;
		sz[u] += sz[v];
		return true;
	}
};

int main() {
	vector<string> board;
	{
		string s;
		while (cin >> s) {
			board.push_back(s);
		}
	}
	const int n = board.size(), m = board[0].size();
	vector<vector<int>> a(n, vector<int>(m, 0));
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			if (board[i][j] == '#') {
				a[i][j] = -1;
			} else if (board[i][j] != '.') {
				a[i][j] = c2m(board[i][j]);
			}
		}
	}
	vector<vector<int>> nota(n, vector<int>(m, 0));
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			if (board[i][j] == '#') {
				continue;
			}
			if (board[i][j] == '.') {
				for (int di = -1; di <= 1; ++di) {
					for (int dj = -1; dj <= 1; ++dj) {
						if (abs(di) + abs(dj) != 1) {
							continue;
						}
						const int ni = i + di, nj = j + dj;
						if (ni < 0 || ni >= n || nj < 0 || nj >= m || board[ni][nj] == '#') {
							nota[i][j] |= ((di == -1) * 1 + (dj == 1) * 2 + (di == 1) * 4 + (dj == -1) * 8);
						}
					}
				}
				if (__builtin_popcount(nota[i][j]) == 2) {
					a[i][j] = 15 ^ nota[i][j];
				}
			} else {
				nota[i][j] = 15 ^ a[i][j];
			}
		}
	}
	Dsu dsu(n * m);
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			if (board[i][j] == '#') {
				continue;
			}
			for (int msk = a[i][j]; msk; msk &= msk - 1) {
				int b = __builtin_ctz(msk);
				int nx = i - (b == 0) + (b == 2), ny = j + (b == 1) - (b == 3);
				dsu.merge(i * m + j, nx * m + ny);
			}
		}
	}
	while (true) {
		bool nothing = true;
		auto force = [&](int i, int j, bool present, int bit) {
			if (i < 0 || i >= n || j < 0 || j >= m || board[i][j] == '#') {
				assert(!present);
				return;
			}
			if (board[i][j] != '.') {
				assert(!!(a[i][j] & bit) == present);
				return;
			}
			if (present) {
				if (a[i][j] & bit) {
					return;
				}
				a[i][j] |= bit;
				dsu.merge(i * m + j, (i - (bit == 1) + (bit == 4)) * m + (j + (bit == 2) - (bit == 8)));
				nothing = false;
			}
			if (!present) {
				if (nota[i][j] & bit) {
					return;
				}
				nota[i][j] |= bit;
				nothing = false;
			}
			if (__builtin_popcount(nota[i][j]) == 2) {
				a[i][j] = 15 ^ nota[i][j];
				for (int k = 0; k < 4; ++k) {
					if (a[i][j] & (1 << k)) {
						const auto bit = 1 << k;
						dsu.merge(i * m + j, (i - (bit == 1) + (bit == 4)) * m + (j + (bit == 2) - (bit == 8)));
					}
				}
			}
		};
		for (int i = 0; i < n; ++i) {
			for (int j = 0; j < m; ++j) {
				if (a[i][j] == -1) {
					continue;
				}
				for (int k = 0; k < 4; ++k) {
					int ni = i - (k == 0) + (k == 2), nj = j + (k == 1) - (k == 3);
					if (a[i][j] & (1 << k)) {
						force(ni, nj, true, 1 << (k ^ 2));
					} else if (__builtin_popcount(a[i][j]) == 2) {
						force(ni, nj, false, 1 << (k ^ 2));
					} else if (clamp(ni, 0, n - 1) == ni && clamp(nj, 0, m - 1) == nj && board[ni][nj] != '#' && !(a[ni][nj] & (1 << (k ^ 2)))) {
						if (dsu.get(i * m + j) == dsu.get(ni * m + nj)) {
							force(i, j, false, 1 << k);
							force(ni, nj, false, 1 << (k ^ 2));
						}
					}
				}
			}
		}
		if (nothing) {
			break;
		}
	}
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			if (__builtin_popcount(a[i][j]) != 2) {
				continue;
			}
			char need = '?';
			for (char c : {'-', '|', '7', 'F', 'J', 'L'}) {
				if (c2m(c) == a[i][j]) {
					need = c;
					break;
				}
			}
			assert(need != '?');
			if (board[i][j] != '.') {
				assert(board[i][j] == need);
			} else {
				board[i][j] = need;
			}
		}
	}

	int cnt = 0;
	for (auto s : board) {
		// cerr << s << "\n";
		cnt += count(all(s), '.');
	}
	assert(cnt == 0);
	long long ans = 0;
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < m; ++j) {
			ans += c2cost(board[i][j]) * (i + 1000 * j + 1);
		}
	}
	cout << ans << "\n";

	return 0;
}
