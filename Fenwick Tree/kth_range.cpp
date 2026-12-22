#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<int> tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void update(int i) {
        for (; i <= n; i += i & -i) tree[i]++;
    }

    int query(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
};

struct Query {
    int l, r, k, id;
};

int main() {
    int n;
    cin >> n;

    if (!cin || n <= 0 || n > 100000) return 0;

    vector<long long> a(n + 1), values;
    vector<pair<long long, int>> positions;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        values.push_back(a[i]);
        positions.push_back({a[i], i});
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    int q;
    cin >> q;

    if (!cin || q < 0 || q > 100000) return 0;

    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {
        cin >> queries[i].l >> queries[i].r >> queries[i].k;
        queries[i].id = i;

        if (!cin || queries[i].l < 1 ||
            queries[i].r > n ||
            queries[i].l > queries[i].r ||
            queries[i].k < 1 ||
            queries[i].k > queries[i].r - queries[i].l + 1)
            return 0;
    }

    int m = (int)values.size();

    vector<int> low(q, 0), high(q, m - 1);
    vector<int> answer(q);

    sort(positions.begin(), positions.end());

    while (true) {
        vector<vector<int>> buckets(m);
        bool active = false;

        for (int i = 0; i < q; i++) {
            if (low[i] < high[i]) {
                int mid = low[i] + (high[i] - low[i]) / 2;
                buckets[mid].push_back(i);
                active = true;
            }
        }

        if (!active) break;

        BIT bit(n);
        int pointer = 0;

        for (int mid = 0; mid < m; mid++) {
            while (pointer < n &&
                   positions[pointer].first <= values[mid]) {
                bit.update(positions[pointer].second);
                pointer++;
            }

            for (int id : buckets[mid]) {
                int count = bit.query(queries[id].r)
                          - bit.query(queries[id].l - 1);

                if (count >= queries[id].k)
                    high[id] = mid;
                else
                    low[id] = mid + 1;
            }
        }
    }

    for (int i = 0; i < q; i++)
        cout << "Query " << i + 1 << ": "
             << values[low[i]] << '\n';

    return 0;
}
