#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct BIT {
    int n;
    vector<long long> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) t[i] += v;
    }
    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int main() {
    int n;
    cin >> n;
    if (!cin || n < 3 || n > 200000) return 0;

    vector<long long> a(n), c;
    for (auto& x : a) {
        cin >> x;
        c.push_back(x);
    }

    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    BIT leftBit((int)c.size()), rightBit((int)c.size());
    vector<long long> leftGreater(n), rightSmaller(n);

    for (int i = 0; i < n; i++) {
        int r = lower_bound(c.begin(), c.end(), a[i]) - c.begin() + 1;
        leftGreater[i] = i - leftBit.sum(r);
        leftBit.add(r, 1);
    }

    for (int i = n - 1; i >= 0; i--) {
        int r = lower_bound(c.begin(), c.end(), a[i]) - c.begin() + 1;
        rightSmaller[i] = rightBit.sum(r - 1);
        rightBit.add(r, 1);
    }

    long long answer = 0;
    for (int i = 0; i < n; i++)
        answer += leftGreater[i] * rightSmaller[i];

    cout << "Decreasing triplets: " << answer << '\n';
    return 0;
}
