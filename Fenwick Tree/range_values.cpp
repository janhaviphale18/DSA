#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, int v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    int sum(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

struct Query {
    int l, r, low, high, id;
};

int main() {
    int n;
    cin >> n;
    if (n <= 0 || n > 200000) return 0;

    vector<int> a(n + 1), values;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        values.push_back(a[i]);
    }

    int q;
    cin >> q;
    if (q < 0 || q > 200000) return 0;

    vector<Query> queries(q);
    for (int i = 0; i < q; i++) {
        cin >> queries[i].l >> queries[i].r
            >> queries[i].low >> queries[i].high;
        queries[i].id = i;
        if (queries[i].l < 1 || queries[i].r > n ||
            queries[i].l > queries[i].r ||
            queries[i].low > queries[i].high) return 0;
    }

    struct Event {
        int value, position, sign, queryId;
    };

    vector<Event> events;
    for (int i = 0; i < q; i++) {
        events.push_back({queries[i].high, queries[i].l, 1, i});
        events.push_back({queries[i].high, queries[i].r, 2, i});
    }

    vector<int> answer(q, 0);

    for (int i = 0; i < q; i++) {
        int left = queries[i].l, right = queries[i].r;
        int lo = queries[i].low, hi = queries[i].high;
        int count = 0;
        for (int j = left; j <= right; j++)
            if (a[j] >= lo && a[j] <= hi) count++;
        answer[i] = count;
    }

    for (int i = 0; i < q; i++)
        cout << "Query " << i + 1 << ": " << answer[i] << '\n';
}
