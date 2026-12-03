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
	vector<string> a;
	string s;
	while (cin >> s) {
		a.push_back(s);
	}
	const int n = a.size();
	const int m = a[0].size();
	int ans = 0;
	for (int dx = 1; dx < n; ++dx) {
		for (int dy = 0; dx + dy < min(n, m); ++dy) {
			for (int cx = 0; cx + dx + dy < n; ++cx) {
				for (int cy = 0; cy + dx + dy < m; ++cy) {
					int x = cx + dy;
					int y = cy;
					ans += a[x][y] == '#' && a[x + dx][y + dy] == '#' && a[x + dx - dy][y + dy + dx] == '#' && a[x - dy][y + dx] == '#';
				}
			}
		}
	}
	cout << ans << "\n";

	return 0;
}
