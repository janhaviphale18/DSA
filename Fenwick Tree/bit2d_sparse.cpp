#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Operation {
    int type;
    long long x1, y1, x2, y2, value;
};

struct Fenwick2D {
    int n;
    vector<long long> xs;
    vector<vector<long long>> ys;
    vector<vector<long long>> tree;

    Fenwick2D(const vector<pair<long long, long long>>& points) {
        for (auto p : points)
            xs.push_back(p.first);

        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());

        n = (int)xs.size();
        ys.resize(n + 1);
        tree.resize(n + 1);

        for (auto p : points) {
            int x = lower_bound(xs.begin(), xs.end(), p.first)
                    - xs.begin() + 1;

            for (int i = x; i <= n; i += i & -i)
                ys[i].push_back(p.second);
        }

        for (int i = 1; i <= n; i++) {
            sort(ys[i].begin(), ys[i].end());
            ys[i].erase(unique(ys[i].begin(), ys[i].end()), ys[i].end());
            tree[i].assign(ys[i].size() + 1, 0);
        }
    }

    void update(long long x, long long y, long long value) {
        int pos = lower_bound(xs.begin(), xs.end(), x)
                  - xs.begin() + 1;

        for (int i = pos; i <= n; i += i & -i) {
            int j = lower_bound(ys[i].begin(), ys[i].end(), y)
                    - ys[i].begin() + 1;

            for (; j < (int)tree[i].size(); j += j & -j)
                tree[i][j] += value;
        }
    }

    long long prefix(long long x, long long y) {
        int pos = upper_bound(xs.begin(), xs.end(), x)
                  - xs.begin();

        long long answer = 0;

        for (int i = pos; i > 0; i -= i & -i) {
            int j = upper_bound(ys[i].begin(), ys[i].end(), y)
                    - ys[i].begin();

            for (; j > 0; j -= j & -j)
                answer += tree[i][j];
        }

        return answer;
    }

    long long rectangle(long long x1, long long y1,
                        long long x2, long long y2) {
        return prefix(x2, y2)
             - prefix(x1 - 1, y2)
             - prefix(x2, y1 - 1)
             + prefix(x1 - 1, y1 - 1);
    }
};

int main() {
    int q;
    cin >> q;

    if (!cin || q < 0 || q > 100000) return 0;

    vector<Operation> operations;
    vector<pair<long long, long long>> points;

    for (int i = 0; i < q; i++) {
        Operation op;
        cin >> op.type;

        if (!cin) return 0;

        if (op.type == 1) {
            cin >> op.x1 >> op.y1 >> op.value;

            if (!cin) return 0;

            points.push_back({op.x1, op.y1});
        }
        else if (op.type == 2) {
            cin >> op.x1 >> op.y1 >> op.x2 >> op.y2;

            if (!cin || op.x1 > op.x2 || op.y1 > op.y2)
                return 0;
        }
        else {
            return 0;
        }

        operations.push_back(op);
    }

    Fenwick2D bit(points);

    for (const Operation& op : operations) {
        if (op.type == 1) {
            bit.update(op.x1, op.y1, op.value);
        }
        else {
            cout << bit.rectangle(
                op.x1, op.y1, op.x2, op.y2
            ) << '\n';
        }
    }

    return 0;
}
