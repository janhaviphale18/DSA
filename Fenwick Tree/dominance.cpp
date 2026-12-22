#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<long long> tree;

    BIT(int n) : n(n), tree(n + 1, 0) {}

    void update(int i) {
        for (; i <= n; i += i & -i) tree[i]++;
    }

    long long query(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
};

struct Point {
    long long x, y;
    int id;
};

int main() {
    int n;
    cin >> n;

    if (!cin || n < 0 || n > 200000) return 0;

    vector<Point> points(n);
    vector<long long> ys;

    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
        points[i].id = i;
        ys.push_back(points[i].y);
    }

    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    sort(points.begin(), points.end(),
         [](const Point& a, const Point& b) {
             if (a.x != b.x) return a.x < b.x;
             return a.y < b.y;
         });

    BIT bit((int)ys.size());
    vector<long long> answer(n, 0);

    int i = 0;

    while (i < n) {
        int j = i;

        while (j < n && points[j].x == points[i].x)
            j++;

        for (int p = i; p < j; p++) {
            int rank = lower_bound(
                ys.begin(), ys.end(), points[p].y
            ) - ys.begin() + 1;

            answer[points[p].id] = bit.query(rank);
        }

        for (int p = i; p < j; p++) {
            int rank = lower_bound(
                ys.begin(), ys.end(), points[p].y
            ) - ys.begin() + 1;

            bit.update(rank);
        }

        i = j;
    }

    cout << "Dominated points for each input point:\n";

    for (int i = 0; i < n; i++)
        cout << "Point " << i + 1 << ": " << answer[i] << '\n';

    return 0;
}
