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

constexpr int mod = 998'244'353;

int sum(int x, int y) {
	x += y;
	if (x >= mod) {
		x -= mod;
	}
	return x;
}

int dif(int x, int y) {
	x -= y;
	if (x < 0) {
		x += mod;
	}
	return x;
}

int prod(int x, int y) {
	return 1ll * x * y % mod;
}

int pw(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) {
			res = prod(res, a);
		}
		b >>= 1;
		a = prod(a, a);
	}
	return res;
}

void fft(vector<int>& a) {
	const int n = a.size();
	{
		vector<int> br(n);
		for (int i = 1; i < n; ++i) {
			br[i] = br[i & (i - 1)] | (n >> (1 + __builtin_ctz(i)));
		}
		for (int i = 0; i < n; ++i) {
			if (i < br[i]) {
				swap(a[i], a[br[i]]);
			}
		}
	}
	for (int len = 1; len < n; len <<= 1) {
		const auto root = pw(3, (mod - 1) / (2 * len));
		for (int start = 0; start < n; start += 2 * len) {
			int cur = 1;
			for (int i = 0; i < len; ++i) {
				auto x = a[start + i], y = prod(a[start + len + i], cur);
				a[start + i] = sum(x, y);
				a[start + len + i] = dif(x, y);
				cur = prod(cur, root);
			}
		}
	}
}

void ifft(vector<int>& a) {
	const int n = a.size();
	fft(a);
	const int denom = pw(n, mod - 2);
	reverse(1 + all(a));
	for (auto& x : a) {
		x = prod(x, denom);
	}
}

vector<int> mult(vector<int>& p, vector<int>& q) {
	const int n = p.size();
	const int n2 = 1 << (33 - __builtin_clz(n - 1));
	p.resize(n2);
	q.resize(n2);
	fft(p);
	fft(q);
	for (int i = 0; i < n2; ++i) {
		p[i] = prod(p[i], q[i]);
	}
	ifft(p);
	p.resize(2 * n - 1);
	return p;
}

vector<int> bad_dists(vector<int> p, vector<int> q) {
	assert(p.size() == q.size());
	const int n = p.size();
	reverse(all(q));
	auto r = mult(p, q);
	p.assign(n, 0);
	for (int i = 0; i < 2 * n - 1; ++i) {
		if (r[i] != 0) {
			p[abs(i - (n - 1))] = 1;
		}
	}
	vector<int> res;
	for (int i = 1; i < n; ++i) {
		if (p[i]) {
			res.push_back(i);
		}
	}
	return res;
}

const string alphabet = "rgvboy";

int f(const string& s) {
	const int n = s.length();
	vector<int> bad(n);
	for (int bit = 0; bit < 3; ++bit) {
		vector<int> p(n), q(n);
		for (int i = 0; i < n; ++i) {
			if (s[i] != '?') {
				(((int)alphabet.find(s[i]) & (1 << bit)) ? p : q)[i] = 1;
			}
		}
		auto tmp = bad_dists(p, q);
		for (int i : tmp) {
			bad[i] = 1;
		}
	}
	for (int i = 1; i < n; ++i) {
		for (int j = i + i; j < n; j += i) {
			bad[i] |= bad[j];
		}
	}
	for (int i = 1; i < n; ++i) {
		if (!bad[i]) {
			return i;
		}
	}
	return n;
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
