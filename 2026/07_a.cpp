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

	set<pair<int, int>> S;
	auto upd = [&](string s) {
		if (auto it = occurs.find(s); it != occurs.end()) {
			for (int i : it->second) {
				S.erase({conds[i].rem, i});
				S.insert({--conds[i].rem, i});
			}
		}
	};
	for (const auto& p : coords) {
		upd(p.first);
	}
	while (!S.empty()) {
		if (S.begin()->first > 1) {
			break;
		}
		int idx = S.begin()->second;
		S.erase(S.begin());
		if (!coords.contains(conds[idx].a)) {
			if (conds[idx].c.empty()) {
				auto [x, y] = coords.at(conds[idx].b);
				x -= conds[idx].dx, y -= conds[idx].dy;
				coords[conds[idx].a] = {x, y};
			} else {
				auto [bx, by] = coords.at(conds[idx].b);
				auto [cx, cy] = coords.at(conds[idx].c);
				coords[conds[idx].a] = {2 * bx - cx, 2 * by - cy};
			}
			upd(conds[idx].a);
		} else if (!coords.contains(conds[idx].b)) {
			if (conds[idx].c.empty()) {
				auto [x, y] = coords.at(conds[idx].a);
				x += conds[idx].dx, y += conds[idx].dy;
				coords[conds[idx].b] = {x, y};
			} else {
				auto [ax, ay] = coords.at(conds[idx].a);
				auto [cx, cy] = coords.at(conds[idx].c);
				assert((ax + cx) % 2 == 0);
				assert((ay + cy) % 2 == 0);
				coords[conds[idx].b] = {(ax + cx) / 2, (ay + cy) / 2};
			}
			upd(conds[idx].b);
		} else if (!coords.contains(conds[idx].c)) {
			auto [ax, ay] = coords.at(conds[idx].a);
			auto [bx, by] = coords.at(conds[idx].b);
			coords[conds[idx].c] = {2 * bx - ax, 2 * by - ay};
			upd(conds[idx].c);
		}
	}
	auto [x, y] = coords.at("SHOVEL");
	cout << x << "," << y << "\n";

	return 0;
}
