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
	int center = 0;
	while (a[center].empty() || !all_of(all(ds), [&](const auto& v) { return v[center] == ds[0][center]; })) {
		++center;
	}
	cout << center << "\n";

	return 0;
}
