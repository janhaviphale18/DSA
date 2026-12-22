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
};

struct Event {
    long long x, y1, y2;
    int id, sign;
    bool inclusive;
};

int main() {
    int n;
    cin >> n;

    if (!cin || n < 0 || n > 200000) return 0;

    vector<Point> points(n);
    vector<long long> ys;

    for (auto& p : points) {
        cin >> p.x >> p.y;
        ys.push_back(p.y);
    }

    int q;
    cin >> q;

    if (!cin || q < 0 || q > 200000) return 0;

    vector<Event> events;
    vector<long long> answer(q, 0);

    for (int i = 0; i < q; i++) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        if (!cin || x1 > x2 || y1 > y2) return 0;

        events.push_back({x1, y1, y2, i, -1, false});
        events.push_back({x2, y1, y2, i, 1, true});
        ys.push_back(y1);
        ys.push_back(y2);
    }

    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    sort(points.begin(), points.end(),
         [](const Point& a, const Point& b) {
             return a.x < b.x;
         });

    sort(events.begin(), events.end(),
         [](const Event& a, const Event& b) {
             if (a.x != b.x) return a.x < b.x;
             return a.inclusive < b.inclusive;
         });

    BIT bit((int)ys.size());
    int pointer = 0;

    for (const Event& event : events) {
        while (pointer < n &&
               (points[pointer].x < event.x ||
                (event.inclusive && points[pointer].x == event.x))) {
            int rank = lower_bound(
                ys.begin(), ys.end(), points[pointer].y
            ) - ys.begin() + 1;

            bit.update(rank);
            pointer++;
        }

        int left = lower_bound(
            ys.begin(), ys.end(), event.y1
        ) - ys.begin();

        int right = upper_bound(
            ys.begin(), ys.end(), event.y2
        ) - ys.begin();

        answer[event.id] += event.sign *
            (bit.query(right) - bit.query(left));
    }

    for (int i = 0; i < q; i++)
        cout << "Rectangle " << i + 1 << ": "
             << answer[i] << " points\n";

    return 0;
}
