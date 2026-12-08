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
	string s;
	cin >> s;
	cin >> s;
	long long start;
	int len;
	{
		string t;
		cin >> t;
		cin >> t;
		cin >> start;
		cin >> t;
		cin >> t;
		cin >> len;

		start += 100000000000000;
	}

	int steps = 0;
	while ((int)s.length() + 1ll * steps * (steps + 1) / 2 < start - 1 + len) {
		++steps;
	}
	vector<long long> pos(len);
	iota(all(pos), start - 1);
	long long cur_len = 1ll * steps * (steps + 1) / 2 + (int)s.length();
	for (int i = steps; i > 0; --i) {
		for (int j = 0; j < len; ++j) {
			while (pos[j] >= cur_len - i) {
				pos[j] = i - 1 + (cur_len - 1 - pos[j]);
			}
		}
		cur_len -= i;
	}
	string res;
	for (int i = 0; i < len; ++i) {
		res += s[pos[i]];
	}
	cout << res << "\n";

	return 0;
}
