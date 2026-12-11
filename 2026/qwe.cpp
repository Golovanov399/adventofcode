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

const long long INF = 1e18;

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

	map<long long, long long> M;
	M[-INF] += 1;
	M[+INF] -= 1;
	for (const auto& op : ops) {
		map<long long, long long> N;
		long long cur = 0;
		long long last = LLONG_MIN;
		auto add = [&](long long x, long long y, long long ad) {
			N[min(x, y)] += cur;
			N[max(x, y) + 1] -= cur;
		};
		for (auto [t, v] : M) {
			if (cur) {
				assert(cur > 0);
				if (op.cond_type == '<' && op.cond_arg > last && op.cond_arg < t) {
					add(f(last, op), f(op.cond_arg - 1, op), cur);
					add(f(t - 1, op), f(op.cond_arg, op), cur);
				} else if (op.cond_type == '>' && op.cond_arg >= last && op.cond_arg < t - 1) {
					add(f(last, op), f(op.cond_arg, op), cur);
					add(f(t - 1, op), f(op.cond_arg + 1, op), cur);
				} else {
					add(f(last, op), f(t - 1, op), cur);
				}
			}
			last = t;
			cur += v;
		}
		for (auto it = N.begin(); it != N.end();) {
			if (it->second == 0) {
				++it;
				N.erase(prev(it));
			} else {
				++it;
			}
		}
		M.swap(N);
	}
	long long cur = 0;
	for (auto [k, v] : M) {
		if (k > 2026) {
			cout << cur << "\n";
			return 0;
		}
		cur += v;
	}
	cout << cur << "\n";

	return 0;
}
