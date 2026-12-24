#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

#include "atcoder/fenwicktree.hpp"

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
 
	int n, q;
	cin >> n >> q;
 
	vector<int> p(n);
	for (auto &x: p) cin >> x;
 
	vector<int> ls(n), rs(n);
 
	{
		vector<int> stk = {-1};
 
		for (int i = 0; i < n; i ++) {
			while (stk.back() != -1 && p[stk.back()] < p[i]) {
				stk.pop_back();
			}
			ls[i] = stk.back() + 1;
			stk.emplace_back(i);
		}
	}
 
	{
		vector<int> stk = {n};
 
		for (int i = n - 1; i >= 0; i --) {
			while (stk.back() != n && p[stk.back()] < p[i]) {
				stk.pop_back();
			}
			rs[i] = stk.back();
			stk.emplace_back(i);
		}
	}
 
	vector<pair<int, int>> queries(q);
	for (auto &[l, r]: queries) cin >> l >> r, l --, r --;
 
	vector<ll> ans(q, 0);
 
	{
		vector<vector<int>> to_answer(n);
		for (int i = 0; i < q; i ++) to_answer[queries[i].second].emplace_back(i);
 
		atcoder::fenwick_tree<ll> fen_sum(n + 1);
		atcoder::fenwick_tree<int> fen_cnt(n + 1);
 
		for (int i = 0; i < n; i ++) {
			fen_sum.add(ls[i], ls[i]);
			fen_cnt.add(ls[i], 1);
 
			for (auto &idx: to_answer[i]) {
				auto [vl, vr] = queries[idx];
 
				auto s = fen_sum.sum(vl + 1, n + 1);
				auto c = fen_cnt.sum(vl + 1, n + 1);
 
				ans[idx] -= s;
				ans[idx] -= 1ll * (vr - vl + 1 - c) * vl;
			}
		}
	}
 
	{
		vector<vector<int>> to_answer(n);
		for (int i = 0; i < q; i ++) to_answer[queries[i].first].emplace_back(i);
 
		atcoder::fenwick_tree<ll> fen_sum(n + 1);
		atcoder::fenwick_tree<int> fen_cnt(n + 1);
 
		for (int i = n - 1; i >= 0; i --) {
			fen_sum.add(rs[i], rs[i]);
			fen_cnt.add(rs[i], 1);
 
			for (auto &idx: to_answer[i]) {
				auto [vl, vr] = queries[idx];
 
				auto s = fen_sum.sum(0, vr + 1);
				auto c = fen_cnt.sum(0, vr + 1);
 
				ans[idx] += s;
				ans[idx] += 1ll * (vr - vl + 1 - c) * (vr + 1);
				ans[idx] -= vr - vl + 1;
			}
		}
	}
 
	for (auto &x: ans) cout << x << '\n';
 
	return 0;
}