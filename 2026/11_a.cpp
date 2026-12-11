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

struct Op {
	char type;
	long long arg;
	char cond_type;
	long long cond_arg;
};

long long f(long long x, const Op& op) {
	if (op.cond_type == '<' && x >= op.cond_arg) {
		return x;
	}
	if (op.cond_type == '>' && x <= op.cond_arg) {
		return x;
	}
	if (op.type == '+') {
		return op.arg + x;
	} else {
		return op.arg - x;
	}
}

int main() {
	vector<Op> ops;
	{
		string line;
		while (true) {
			line = read_line();
			if (line.empty()) {
				break;
			}
			istringstream ss(line);
			string s;
			Op op{'?', 0, '?', 0};
			ss >> s;
			assert(s == "acc");
			ss >> s;
			assert(s == "=");
			ss >> s;
			if (s == "acc") {
				ss >> s;
				assert(s == "+");
				op.type = '+';
				ss >> s;
				op.arg = stoll(s);
			} else {
				op.arg = stoll(s);
				ss >> s;
				assert(s == "-");
				op.type = '-';
				ss >> s;
				assert(s == "acc");
			}
			if (ss >> s) {
				assert(s == "if");
				ss >> s;
				assert(s == "acc");
				ss >> op.cond_type;
				ss >> op.cond_arg;
			}
			ops.push_back(op);
		}
	}

	long long x = 2026;
	for (const auto& op : ops) {
		x = f(x, op);
	}
	cout << x << "\n";

	return 0;
}
