#include <cstdio>
#include <algorithm>
#include <vector>
#include <climits>

using namespace std;

class SegmentTree {
private:
    vector<long long> tree;    // segment tree for minimum
    vector<long long> lazy;    // lazy propagation
    int n;                     // number of leaf nodes (x-1 segments)

    void build(int node, int left, int right, long long initial_value) {
        if (left == right) {
            tree[node] = initial_value;
            return;
        }
        int mid = (left + right) / 2;
        build(node * 2, left, mid, initial_value);
        build(node * 2 + 1, mid + 1, right, initial_value);
        tree[node] = min(tree[node * 2], tree[node * 2 + 1]);
    }

    void push_down(int node) {
        if (lazy[node] != 0) {
            tree[node * 2] += lazy[node];
            tree[node * 2 + 1] += lazy[node];
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
            lazy[node] = 0;
        }
    }

    long long query_min(int node, int left, int right, int ql, int qr) {
        if (ql <= left && right <= qr) {
            return tree[node];
        }
        push_down(node);
        int mid = (left + right) / 2;
        long long res = LLONG_MAX;
        if (ql <= mid) {
            res = min(res, query_min(node * 2, left, mid, ql, qr));
        }
        if (qr > mid) {
            res = min(res, query_min(node * 2 + 1, mid + 1, right, ql, qr));
        }
        return res;
    }

    void range_update(int node, int left, int right, int ul, int ur, long long delta) {
        if (ul <= left && right <= ur) {
            tree[node] += delta;
            lazy[node] += delta;
            return;
        }
        push_down(node);
        int mid = (left + right) / 2;
        if (ul <= mid) {
            range_update(node * 2, left, mid, ul, ur, delta);
        }
        if (ur > mid) {
            range_update(node * 2 + 1, mid + 1, right, ul, ur, delta);
        }
        tree[node] = min(tree[node * 2], tree[node * 2 + 1]);
    }

public:
    SegmentTree(int size, long long initial_value) {
        n = size;
        tree.resize(4 * n);
        lazy.resize(4 * n, 0);
        build(1, 0, n - 1, initial_value);
    }

    long long range_min(int l, int r) {
        return query_min(1, 0, n - 1, l, r);
    }

    void update_range(int l, int r, long long delta) {
        range_update(1, 0, n - 1, l, r, delta);
    }
};

int main() {
    int x, k, p;
    scanf("%d %d %d", &x, &k, &p);

    // There are x stations, so x-1 segments
    int segments = x - 1;

    // Initialize segment tree with k seats for each segment
    SegmentTree segtree(segments, k);

    for (int i = 0; i < p; i++) {
        int u, v, n;
        scanf("%d %d %d", &u, &v, &n);

        // Convert to 0-based indexing for segments
        // u to v means segments from u-1 to v-2 (inclusive)
        int left = u - 1;
        int right = v - 2;

        if (left > right) {
            // This shouldn't happen if u < v, but just in case
            putchar('T');
            putchar('\n');
            continue;
        }

        // Check if minimum seats in range >= n
        long long min_seats = segtree.range_min(left, right);

        if (min_seats >= n) {
            // Enough seats, allocate them
            segtree.update_range(left, right, -n);
            putchar('T');
        } else {
            // Not enough seats
            putchar('N');
        }
        putchar('\n');
    }

    return 0;
}