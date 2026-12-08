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
	int start, len;
	{
		string t;
		cin >> t;
		cin >> t;
		cin >> start;
		cin >> t;
		cin >> t;
		cin >> len;
	}
	for (int i = 1; (int)s.length() < start - 1 + len; ++i) {
		string t = s.substr(i - 1, i);
		reverse(all(t));
		s += t;
	}
	cout << s.substr(start - 1, len) << "\n";

	return 0;
}
