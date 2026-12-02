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

const string road = "roygbv";

int main() {
	string s;
	cin >> s;
	sort(all(s), [&](auto c, auto d) {
		return ((int)road.find(c) + 5) % 6 > ((int)road.find(d) + 5) % 6;
	});
	int cur = 0;
	for (char c : s) {
		int rem = road.find(c);
		rem += cur / 6 * 6;
		if (rem <= cur) {
			rem += 6;
		}
		cur = rem;
	}
	cout << cur << "\n";

	return 0;
}
