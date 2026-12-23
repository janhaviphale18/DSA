#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Fenwick {
    int n;
    vector<long long> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void update(int i, long long value) {
        while (i <= n) {
            bit[i] += value;
            i += i & -i;
        }
    }

    long long query(int i) const {
        long long result = 0;
        while (i > 0) {
            result += bit[i];
            i -= i & -i;
        }
        return result;
    }
};

void print128(__int128 value) {
    if (value == 0) {
        cout << 0;
        return;
    }

    if (value < 0) {
        cout << '-';
        value = -value;
    }

    string digits;
    while (value > 0) {
        digits.push_back(char('0' + value % 10));
        value /= 10;
    }

    reverse(digits.begin(), digits.end());
    cout << digits;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cout << "Enter array size: ";
    if (!(cin >> n) || n < 1) {
        cout << "Invalid input.\n";
        return 1;
    }

    vector<long long> a(n), values;
    cout << "Enter array elements: ";
    for (auto &x : a) {
        if (!(cin >> x)) {
            cout << "Invalid input.\n";
            return 1;
        }
        values.push_back(x);
    }

    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    Fenwick countTree((int)values.size());
    Fenwick sumTree((int)values.size());

    long long seenCount = 0;
    __int128 seenSum = 0;
    __int128 answer = 0;

    for (long long x : a) {
        int rank = lower_bound(values.begin(), values.end(), x) - values.begin() + 1;

        long long lessOrEqualCount = countTree.query(rank);
        long long greaterCount = seenCount - lessOrEqualCount;

        __int128 lessOrEqualSum = sumTree.query(rank);
        __int128 greaterSum = seenSum - lessOrEqualSum;

        answer += greaterSum - (__int128)x * greaterCount;

        countTree.update(rank, 1);
        sumTree.update(rank, x);
        ++seenCount;
        seenSum += x;
    }

    cout << "Weighted inversion sum: ";
    print128(answer);
    cout << '\n';

    return 0;
}
