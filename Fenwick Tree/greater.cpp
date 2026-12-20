#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i) {
        for (; i <= n; i += i & -i) t[i]++;
    }
    int sum(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

struct Query {
    int l, r, id;
    long long k;
};

int main() {
    int n;
    cin >> n;
    if (!cin || n <= 0 || n > 200000) return 0;

    vector<pair<long long, int>> elements(n);
    for (int i = 0; i < n; i++) {
        cin >> elements[i].first;
        elements[i].second = i + 1;
    }

    int q;
    cin >> q;
    if (!cin || q < 0 || q > 200000) return 0;

    vector<Query> queries(q);
    for (int i = 0; i < q; i++) {
        cin >> queries[i].l >> queries[i].r >> queries[i].k;
        queries[i].id = i;
        if (!cin || queries[i].l < 1 ||
            queries[i].r > n || queries[i].l > queries[i].r)
            return 0;
    }

    sort(elements.begin(), elements.end(),
         [](const auto& a, const auto& b) {
             return a.first > b.first;
         });

    sort(queries.begin(), queries.end(),
         [](const Query& a, const Query& b) {
             return a.k > b.k;
         });

    BIT bit(n);
    vector<int> answer(q);
    int pointer = 0;

    for (const Query& query : queries) {
        while (pointer < n &&
               elements[pointer].first > query.k) {
            bit.add(elements[pointer].second);
            pointer++;
        }

        answer[query.id] =
            bit.sum(query.r) - bit.sum(query.l - 1);
    }

    for (int x : answer) cout << x << '\n';
    return 0;
}
