#include <bits/stdc++.h>
#include <cassert>

#include "lib/math/matrix/rect.h"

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

struct Cond {
	string a, b, c;
	int dx, dy;
	int rem;
};

pair<int, int> f(const string& s) {
	const int i = s.find(',');
	return {stoi(s.substr(0, i)), stoi(s.substr(i + 1))};
}

int main() {
	map<string, pair<int, int>> coords;
	vector<Cond> conds;
	map<string, vector<int>> occurs;

	{
		string s;
		while (cin >> s) {
			auto name = s;
			cin >> s;
			assert(s == "is");
			cin >> s;
			if (s == "at") {
				cin >> s;
				coords[name] = f(s);
			} else if (s == "between") {
				string a, b;
				cin >> a >> s >> b;
				assert(s == "and");
				occurs[a].push_back(conds.size());
				occurs[name].push_back(conds.size());
				occurs[b].push_back(conds.size());
				conds.push_back({a, name, b, 0, 0, 3});
			} else {
				auto [x, y] = f(s);
				cin >> s;
				assert(s == "from");
				cin >> s;
				occurs[name].push_back(conds.size());
				occurs[s].push_back(conds.size());
				conds.push_back({s, name, "", x, y, 2});
			}
		}
	}

	vector<string> all_names;
	for (const auto& p : occurs) {
		all_names.push_back(p.first);
	}
	auto get_idx = [&](const string& s) {
		return lower_bound(all(all_names), s) - all_names.begin();
	};
	const int n = all_names.size();
	const int sz = conds.size() + coords.size();
	vector<vector<double>> A(sz, vector<double>(n, 0));
	vector<double> Bx(sz), By(sz);
	int cur = 0;
	for (const auto& [k, p] : coords) {
		A[cur][get_idx(k)] = 1;
		Bx[cur] = p.first;
		By[cur] = p.second;
		++cur;
	}
	for (const auto& c : conds) {
		if (c.c.empty()) {
			A[cur][get_idx(c.a)] -= 1;
			A[cur][get_idx(c.b)] += 1;
			Bx[cur] += c.dx;
			By[cur] += c.dy;
		} else {
			A[cur][get_idx(c.a)] += 1;
			A[cur][get_idx(c.b)] -= 2;
			A[cur][get_idx(c.c)] += 1;
		}
		++cur;
	}
	assert(cur == sz);

	auto mat = RectMatrix<double>(sz, n);
	mat.a = A;
	const auto xs = *mat.solve_linear_system(Bx);
	const auto ys = *mat.solve_linear_system(By);
	const int idx = get_idx("X");
	cout << (int)round(xs[idx]) << "," << (int)round(ys[idx]) << "\n";

	return 0;
}
