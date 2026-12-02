#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;



class Solution {
    static constexpr long long MOD = 1000000007LL;

    struct Node {
        long long sum = 0;
        long long sq = 0;
        long long lazy = 0;
    };

    vector<Node> tree;

    void apply(int node, int l, int r, long long v) {
        long long len = r - l + 1;

        tree[node].sq = (
            tree[node].sq
            + 2 * v * tree[node].sum
            + v * v * len
        ) % MOD;

        tree[node].sum = (
            tree[node].sum + v * len
        ) % MOD;

        tree[node].lazy += v;
    }

    void push(int node, int l, int r) {
        if (tree[node].lazy == 0 || l == r)
            return;

        int mid = l + (r - l) / 2;
        long long v = tree[node].lazy;

        apply(node * 2, l, mid, v);
        apply(node * 2 + 1, mid + 1, r, v);

        tree[node].lazy = 0;
    }

    void update(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql)
            return;

        if (ql <= l && r <= qr) {
            apply(node, l, r, 1);
            return;
        }

        push(node, l, r);

        int mid = l + (r - l) / 2;

        update(node * 2, l, mid, ql, qr);
        update(node * 2 + 1, mid + 1, r, ql, qr);

        tree[node].sum = (
            tree[node * 2].sum
            + tree[node * 2 + 1].sum
        ) % MOD;

        tree[node].sq = (
            tree[node * 2].sq
            + tree[node * 2 + 1].sq
        ) % MOD;
    }

public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size();
        tree.assign(4 * n, Node{});

        unordered_map<int, int> last;
        long long ans = 0;

        for (int r = 0; r < n; r++) {
            int p = -1;

            if (last.count(nums[r]))
                p = last[nums[r]];

            update(1, 0, n - 1, p + 1, r);

            last[nums[r]] = r;

            ans = (ans + tree[1].sq) % MOD;
        }

        return (int)ans;
    }
};


int main()
{
    vector<int> nums = {1, 2, 1};
    Solution s;
    cout << s.sumCounts(nums) << endl;
    return 0;
}