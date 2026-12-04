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

int f(const string& s) {
	for (int i = 1;; ++i) {
		bool ok = true;
		for (int j = 0; j < i; ++j) {
			int mask = 0;
			for (int k = j; k < (int)s.length(); k += i) {
				if (s[k] != '?') {
					mask |= (1 << (s[k] - 'a'));
				}
			}
			ok &= (mask & (mask - 1)) == 0;
		}
		if (ok) {
			return i;
		}
	}
}

int main() {
	string s, tot;
	while (cin >> s) {
		tot += s;
	}
	cerr << tot.size() << "\n";
	cout << f(tot) << "\n";

	return 0;
}
