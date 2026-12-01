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
	auto a = read_ints();
	map<int, int> M;
	for (int x : a) {
		M[x] += 1;
	}
	vector<pair<int, int>> cnt;
	for (auto [k, v] : M) {
		cnt.push_back({v, k});
	}
	sort(all(cnt));
	reverse(all(cnt));
	assert(cnt[2].first != cnt[3].first);
	cout << cnt[0].second * cnt[1].second * cnt[2].second << "\n";

	return 0;
}
