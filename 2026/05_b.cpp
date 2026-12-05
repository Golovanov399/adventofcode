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

struct Button {
	char type;
	int a, b;
};

int f(int x, const Button& btn) {
	if (btn.type == 'a') {
		return stoi(to_string(x) + to_string(btn.a));
	} else if (btn.type == '*') {
		return x * btn.a;
	} else if (btn.type == '/') {
		return x / btn.a;
	} else if (btn.type == 'r') {
		assert(btn.a < 10);
		assert(btn.b < 10);
		auto s = to_string(x);
		for (char& c : s) {
			if (c == '0' + btn.a) {
				c = '0' + btn.b;
			}
		}
		return stoi(s);
	} else if (btn.type == '8') {
		int cur = 1;
		int res = 0;
		while (x) {
			res += cur * (x % 8);
			x /= 8;
			cur *= 10;
		}
		return res;
	} else if (btn.type == '<') {
		return x / 10;
	} else {
		assert(false);
	}
}

int main() {
	vector<Button> btns;
	string s;
	while (cin >> s) {
		assert(s[0] == '[');
		s = s.substr(1, (int)s.size() - 2);
		if (s[0] == '*') {
			btns.push_back({'*', stoi(s.substr(1)), 0});
		} else if (s[0] == '/') {
			btns.push_back({'/', stoi(s.substr(1)), 0});
		} else if (s == "oct") {
			btns.push_back({'8', 0, 0});
		} else if (s == "bksp") {
			btns.push_back({'<', 0, 0});
		} else if (s.find('-') != string::npos) {
			int i = s.find('-');
			btns.push_back({'r', stoi(s.substr(0, i)), stoi(s.substr(i + 2))});
		} else {
			btns.push_back({'a', stoi(s), 0});
		}
	}

	set<int> can = {0};
	set<int> last = can;
	while (!last.empty()) {
		set<int> nx;
		for (int x : last) {
			for (const auto& b : btns) {
				int y = f(x, b);
				if (y <= 9999 && !can.contains(y)) {
					can.insert(y);
					nx.insert(y);
				}
			}
		}
		nx.swap(last);
	}
	int sum = 0;
	for (int x : can) {
		sum += x;
	}
	cout << sum << "\n";

	return 0;
}
