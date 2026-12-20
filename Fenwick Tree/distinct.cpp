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
    int l, r, id;
};

int main() {
    int n;
    cin >> n;
    if (!cin || n <= 0 || n > 200000) return 0;

    vector<long long> a(n + 1), values;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        values.push_back(a[i]);
    }

    int q;
    cin >> q;
    if (!cin || q < 0 || q > 200000) return 0;

    vector<Query> queries(q);
    for (int i = 0; i < q; i++) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].id = i;
        if (!cin || queries[i].l < 1 ||
            queries[i].r > n || queries[i].l > queries[i].r)
            return 0;
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    sort(queries.begin(), queries.end(),
         [](const Query& a, const Query& b) {
             return a.r < b.r;
         });

    BIT bit(n);
    vector<int> last(values.size(), 0), answer(q);
    int pointer = 0;

    for (int i = 1; i <= n; i++) {
        int rank = lower_bound(values.begin(), values.end(), a[i])
                   - values.begin();

        if (last[rank] != 0) bit.add(last[rank], -1);

        bit.add(i, 1);
        last[rank] = i;

        while (pointer < q && queries[pointer].r == i) {
            answer[queries[pointer].id] =
                bit.sum(i) - bit.sum(queries[pointer].l - 1);
            pointer++;
        }
    }

    for (int x : answer) cout << x << '\n';
    return 0;
}
