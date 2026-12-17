/**
 * Author: yassjd199
 * Problem: https://codeforces.com/contest/609/problem/D
 *
 * Approach:
 * Sort gadgets by their base cost and keep each day's minimum exchange rates
 * with the days they were reached. For a candidate day, merge the two sorted
 * gadget lists by converted price and check the cheapest k gadgets. Binary
 * search for the first affordable day.
 *
 * Complexity: O(n + m log m + k log n) time and O(n + m) space.
 */

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Gadget {
    ll cost;
    int index;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    ll S;
    if (!(cin >> n >> m >> k >> S)) return 0;

    vector<ll> dollarRate(n + 1), poundRate(n + 1);
    for (int day = 1; day <= n; ++day) cin >> dollarRate[day];
    for (int day = 1; day <= n; ++day) cin >> poundRate[day];

    vector<Gadget> dollars, pounds;
    for (int index = 1; index <= m; ++index) {
        int type;
        ll cost;
        cin >> type >> cost;
        if (type == 1) dollars.push_back({cost, index});
        else pounds.push_back({cost, index});
    }

    auto byCost = [](const Gadget& a, const Gadget& b) {
        return tie(a.cost, a.index) < tie(b.cost, b.index);
    };
    sort(dollars.begin(), dollars.end(), byCost);
    sort(pounds.begin(), pounds.end(), byCost);

    vector<pair<ll, int>> minDollar(n + 1), minPound(n + 1);
    for (int day = 1; day <= n; ++day) {
        if (day == 1 || dollarRate[day] < minDollar[day - 1].first)
            minDollar[day] = {dollarRate[day], day};
        else
            minDollar[day] = minDollar[day - 1];

        if (day == 1 || poundRate[day] < minPound[day - 1].first)
            minPound[day] = {poundRate[day], day};
        else
            minPound[day] = minPound[day - 1];
    }

    auto canBuy = [&](int day, bool printPlan) {
        ll spent = 0;
        size_t i = 0, j = 0;

        for (int bought = 0; bought < k; ++bought) {
            bool takeDollar = i < dollars.size() &&
                (j == pounds.size() ||
                 dollars[i].cost * minDollar[day].first <=
                     pounds[j].cost * minPound[day].first);

            if (takeDollar) {
                ll price = dollars[i].cost * minDollar[day].first;
                if (price > S - spent) return false;
                spent += price;
                if (printPlan)
                    cout << dollars[i].index << ' ' << minDollar[day].second << '\n';
                ++i;
            } else if (j < pounds.size()) {
                ll price = pounds[j].cost * minPound[day].first;
                if (price > S - spent) return false;
                spent += price;
                if (printPlan)
                    cout << pounds[j].index << ' ' << minPound[day].second << '\n';
                ++j;
            } else {
                return false;
            }
        }
        return true;
    };

    int left = 1, right = n, answer = -1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (canBuy(mid, false)) {
            answer = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    cout << answer << '\n';
    if (answer != -1) canBuy(answer, true);
    return 0;
}
