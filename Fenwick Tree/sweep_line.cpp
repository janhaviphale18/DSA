#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Point {
    long long x, y;
};

struct Query {
    long long x, y1, y2;
    int index;
};

struct FenwickTree {
    int n;
    vector<long long> tree;

    FenwickTree(int size) {
        n = size;
        tree.assign(n + 1, 0);
    }

    void update(int index, long long value) {
        while (index <= n) {
            tree[index] += value;
            index += index & -index;
        }
    }

    long long query(int index) {
        long long sum = 0;

        while (index > 0) {
            sum += tree[index];
            index -= index & -index;
        }

        return sum;
    }

    long long rangeQuery(int left, int right) {
        return query(right) - query(left - 1);
    }
};

int main() {
    int n;

    cout << "Enter number of points: ";
    if (!(cin >> n) || n < 0 || n > 100000) {
        cout << "Invalid number of points.\n";
        return 0;
    }

    vector<Point> points(n);

    cout << "Enter each point as x y:\n";
    for (int i = 0; i < n; i++) {
        if (!(cin >> points[i].x >> points[i].y)) {
            cout << "Invalid point.\n";
            return 0;
        }
    }

    int q;

    cout << "Enter number of queries: ";
    if (!(cin >> q) || q < 0 || q > 100000) {
        cout << "Invalid query count.\n";
        return 0;
    }

    vector<Query> queries(q);
    vector<long long> ys;

    for (const Point& point : points) {
        ys.push_back(point.y);
    }

    cout << "Enter each query as x y1 y2:\n";
    for (int i = 0; i < q; i++) {
        cin >> queries[i].x >> queries[i].y1 >> queries[i].y2;

        if (!cin || queries[i].y1 > queries[i].y2) {
            cout << "Invalid query.\n";
            return 0;
        }

        queries[i].index = i;
    }

    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
    });

    sort(queries.begin(), queries.end(), [](const Query& a, const Query& b) {
        return a.x < b.x;
    });

    FenwickTree bit((int)ys.size());
    vector<long long> answers(q);

    int pointer = 0;

    for (const Query& query : queries) {
        while (pointer < n && points[pointer].x <= query.x) {
            int position = lower_bound(
                ys.begin(), ys.end(), points[pointer].y
            ) - ys.begin() + 1;

            bit.update(position, 1);
            pointer++;
        }

        int left = lower_bound(
            ys.begin(), ys.end(), query.y1
        ) - ys.begin() + 1;

        int right = upper_bound(
            ys.begin(), ys.end(), query.y2
        ) - ys.begin();

        if (left > right || ys.empty()) {
            answers[query.index] = 0;
        } else {
            answers[query.index] = bit.rangeQuery(left, right);
        }
    }

    cout << "\nPoints satisfying x <= query_x and y1 <= y <= y2:\n";

    for (int i = 0; i < q; i++) {
        cout << "Query " << i + 1 << ": " << answers[i] << '\n';
    }

    return 0;
}