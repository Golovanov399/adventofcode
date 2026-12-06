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

int main() {
	vector<vector<int>> a;
	string s;
	while (cin >> s) {
		int i = s.find('-');
		int u = stoi(s.substr(0, i));
		if ((int)a.size() <= u) {
			a.resize(u + 1);
		}
		s = s.substr(i + 1);
		while (s.find(',') != string::npos) {
			i = s.find(',');
			int v = stoi(s.substr(0, i));
			s = s.substr(i + 1);
			if ((int)a.size() <= v) {
				a.resize(v + 1);
			}
			a[u].push_back(v);
			assert(find(all(a[v]), u) == a[v].end());
			a[v].push_back(u);
		}
		int v = stoi(s);
		if ((int)a.size() <= v) {
			a.resize(v + 1);
		}
		a[u].push_back(v);
		assert(find(all(a[v]), u) == a[v].end());
		a[v].push_back(u);
	}

	const int n = a.size();
	vector<int> corners;
	for (int i = 0; i < n; ++i) {
		if ((int)a[i].size() == 2) {
			corners.push_back(i);
		}
	}
	auto get_dist = [&](int v) {
		vector<int> d(n, -1);
		d[v] = 0;
		vector<int> q = {v};
		for (int i = 0; i < (int)q.size(); ++i) {
			int u = q[i];
			for (int x : a[u]) {
				if (d[x] == -1) {
					d[x] = d[u] + 1;
					q.push_back(x);
				}
			}
		}
		return d;
	};
	vector<vector<int>> ds;
	for (int c : corners) {
		ds.push_back(get_dist(c));
	}
	const int side = round(sqrt(count_if(all(a), [](auto v) { return !v.empty(); }))) - 1;
	if (ds[0][corners[1]] != side) {
		swap(corners[1], corners[2]);
		swap(ds[1], ds[2]);
	}
	if (ds[1][corners[2]] != side) {
		swap(corners[2], corners[3]);
		swap(ds[2], ds[3]);
	}
	assert(ds[2][corners[3]] == side);
	assert(ds[3][corners[0]] == side);
	vector<pair<int, int>> coords(n);
	for (int i = 0; i < n; ++i) {
		if (a[i].empty()) {
			continue;
		}
		int x_plus_y = ds[0][i];
		int x_plus_side_minus_y = ds[1][i];
		int x = (x_plus_y + x_plus_side_minus_y - side) / 2;
		int y = x_plus_y - x;
		assert(x_plus_y == x + y);
		assert(x_plus_side_minus_y == x + side - y);
		coords[i] = {x, y};
		assert(ds[2][i] == 2 * side - x - y);
		assert(ds[3][i] == side - x + y);
	}

	// vector<pair<int, int>> need = {{-1, -1}, {11, 20}, {10, 22}, {12, 20}}; // test
	vector<pair<int, int>> need = {{-1, -1}, {47, 30}, {29, 59}, {56, 35}};
	assert(!a[1].empty());
	assert(!a[2].empty());
	assert(!a[3].empty());
	auto adjust_and_ok = [&]() {
		auto dx = need[1].first - coords[1].first;
		auto dy = need[1].second - coords[1].second;
		for (auto& [x, y] : coords) {
			x += dx;
			y += dy;
		}
		assert(coords[1] == need[1]);
		return coords[2] == need[2] && coords[3] == need[3];
	};
	for ([[maybe_unused]] int orient : {0, 1}) {
		for ([[maybe_unused]] int rot = 0; rot < 4; ++rot) {
			if (adjust_and_ok()) {
				break;
			}
			for (auto& [x, y] : coords) {
				swap(x, y);
				x = -x;
			}
		}
		if (adjust_and_ok()) {
			break;
		}
		for ([[maybe_unused]] auto& [x, y] : coords) {
			y = -y;
		}
	}
	assert(adjust_and_ok());
	// cout << coords[7].first << "," << coords[7].second << "\n"; // test 
	cout << coords[2026].first << "," << coords[2026].second << "\n";

	return 0;
}
