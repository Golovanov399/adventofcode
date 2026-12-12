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

int side = 0;

struct Room {
	vector<string> recursive;
	vector<string> mundane;
	int dist[4][4];

	void find_distances() {
		for (int idx = 0; idx < 4; ++idx) {
			vector<vector<int>> d(side, vector<int>(side, -1));
			int sx = (idx / 2 + idx % 2) * (side / 2), sy = (1 + idx / 2 - idx % 2) * (side / 2);
			assert(mundane[sx][sy] == '.');
			d[sx][sy] = 0;
			vector<pair<int, int>> st = {{sx, sy}};
			for (int i = 0; i < (int)st.size(); ++i) {
				auto [x, y] = st[i];
				for (int dx = -1; dx <= 1; ++dx) {
					for (int dy = -1; dy <= 1; ++dy) {
						if (abs(dx) + abs(dy) != 1) {
							continue;
						}
						const int nx = x + dx, ny = y + dy;
						if (clamp(nx, 0, side - 1) != nx || clamp(ny, 0, side - 1) != ny || mundane[nx][ny] == '#' || d[nx][ny] > -1) {
							continue;
						}
						d[nx][ny] = d[x][y] + 1;
						st.push_back({nx, ny});
					}
				}
			}
			for (int i = 0; i < 4; ++i) {
				dist[idx][i] = d[(i / 2 + i % 2) * (side / 2)][(1 + i / 2 - i % 2) * (side / 2)];
			}
		}
	}
};

using Gigaroom = map<long long, vector<pair<long long, long long>>>;

Gigaroom to_gigaroom(const Room& rm) {
	Gigaroom ds;
	for (int i = 0; i < 4; ++i) {
		for (int j = i + 1; j < 4; ++j) {
			if (rm.dist[i][j] != -1) {
				ds[i].push_back({j, rm.dist[i][j]});
				ds[j].push_back({i, rm.dist[i][j]});
			}
		}
	}
	return ds;
}

long long lu(long long x, long long s) {
	return (x < 2 * s) ? x : (x < 3 * s) ? (x - s) : (x - 3 * s);
}

long long dr(long long x, long long s) {
	return (x >= 2 * s) ? x : (x >= s) ? (x + s) : (x + 3 * s);
}

int main() {
	string s;
	Room rooms[256];
	while (cin >> s) {
		assert(s == "Room");
		cin >> s;
		int idx = s[1];
		cin >> s;
		if (side == 0) {
			side = s.length();
		}
		assert(side == (int)s.length());
		rooms[idx].recursive = {s};
		for (int i = 1; i < side; ++i) {
			cin >> s;
			rooms[idx].recursive.push_back(s);
		}
		for (int i = 0; i < side; ++i) {
			cin >> s;
			rooms[idx].mundane.push_back(s);
		}

		rooms[idx].find_distances();
		// for (int i = 0; i < 4; ++i) {
		// 	for (int j = 0; j < 4; ++j) {
		// 		cerr << rooms[idx].dist[i][j] << " ";
		// 	}
		// 	cerr << "\n";
		// }
		// cerr << "\n";
	}

	Gigaroom gigarooms[256];
	for (int i = 0; i < 256; ++i) {
		if (!rooms[i].mundane.empty()) {
			gigarooms[i] = to_gigaroom(rooms[i]);
		}
	}

	Gigaroom tmp[256];
	long long sd = 1;
	for ([[maybe_unused]] int it = 0; it < 9; ++it) {
		vector<tuple<int, int, long long, long long>> to_search;
		for (int i = 0; i < side; ++i) {
			to_search.push_back({0, i, 0, sd});
			to_search.push_back({i, 0, sd, 2 * sd});
			to_search.push_back({i, side - 1, 2 * sd, 3 * sd});
			to_search.push_back({side - 1, i, 3 * sd, 4 * sd});
		}
		for (int idx = 0; idx < 256; ++idx) {
			const auto& rec = rooms[idx].recursive;
			if (rec.empty()) {
				continue;
			}

			tmp[idx] = {};
			for (auto [i, j, L, R] : to_search) {
				for ([[maybe_unused]] auto [base_idx, _] : gigarooms[(int)rec[i][j]]) {
					if (base_idx < L || base_idx >= R) {
						continue;
					}
					using Pos = tuple<int, int, long long>;
					Pos initial{i, j, base_idx};
					if (base_idx >= 3 * sd) {
						get<0>(initial) += 1;
						get<2>(initial) -= 3 * sd;
					} else if (base_idx >= 2 * sd) {
						get<1>(initial) += 1;
						get<2>(initial) -= sd;
					}
					set<pair<long long, Pos>> S = {{0ll, initial}};
					map<Pos, long long> d = {{initial, 0ll}};
					while (!S.empty()) {
						const auto [dst, pos] = *S.begin();
						S.erase(S.begin());
						const auto [x, y, loc] = pos;
						assert(loc < 2 * sd);
						auto handle = [&](Pos p) {
							auto [x, y, l] = p;
							for (auto [nx, dd] : gigarooms[(int)rec[x][y]].at(l)) {
								long long cand = dst + dd + 1;
								int xx = x, yy = y;
								long long ll = nx;
								if (ll >= 3 * sd) {
									++xx;
									ll -= 3 * sd;
								} else if (ll >= 2 * sd) {
									++yy;
									ll -= sd;
								}
								Pos pos{xx, yy, ll};
								if (!d.contains(pos) || d.at(pos) > cand) {
									S.erase({d[pos], pos});
									S.insert({d[pos] = cand, pos});
								}
							}
						};
						if (x < side && y < side && gigarooms[(int)rec[x][y]].contains(loc)) {
							handle({x, y, loc});
						}
						if (loc < sd) {
							if (x && gigarooms[(int)rec[x - 1][y]].contains(dr(loc, sd))) {
								handle({x - 1, y, dr(loc, sd)});
							}
						} else {
							if (y && gigarooms[(int)rec[x][y - 1]].contains(dr(loc, sd))) {
								handle({x, y - 1, dr(loc, sd)});
							}
						}
					}

					long long from_idx = base_idx;
					if (from_idx < sd) {
						from_idx = from_idx % sd + j * sd;
					} else if (from_idx < 2 * sd) {
						from_idx = from_idx % sd + side * sd + i * sd;
					} else if (from_idx < 3 * sd) {
						from_idx = from_idx % sd + 2 * side * sd + i * sd;
					} else {
						from_idx = from_idx % sd + 3 * side * sd + j * sd;
					}

					for (const auto& [pos, dst] : d) {
						if (dst == 0) {
							continue;
						}
						const auto& [x, y, l] = pos;
						if (l < sd && x == 0) {
							tmp[idx][from_idx].push_back({l % sd + y * sd, dst - 1});
						} else if (l >= sd && y == 0) {
							tmp[idx][from_idx].push_back({l % sd + side * sd + x * sd, dst - 1});
						} else if (l >= sd && y == side) {
							tmp[idx][from_idx].push_back({l % sd + 2 * side * sd + x * sd, dst - 1});
						} else if (l < sd && x == side) {
							tmp[idx][from_idx].push_back({l % sd + 3 * side * sd + y * sd, dst - 1});
						}
					}
				}
			}
		}
		sd *= side;

		for (int idx = 0; idx < 256; ++idx) {
			gigarooms[idx] = tmp[idx];
			if (!gigarooms[idx].empty()) {
				cerr << gigarooms[idx].size() << " ";
			}
		}
		cerr << "\n";

		// for (auto [k, tt] : gigarooms[(int)'T']) {
		// 	for (auto [v, d] : tt) {
		// 		cerr << k << " -> " << v << ": " << d << "\n";
		// 	}
		// }
	}

	long long best = 1e18;
	for (auto [from, tod] : gigarooms[(int)'T']) {
		if (from >= sd && from < 2 * sd) {
			for (auto [to, d] : tod) {
				if (to >= 2 * sd && to < 3 * sd) {
					best = min(best, d);
				}
			}
		}
	}
	cout << best << "\n";

	return 0;
}
