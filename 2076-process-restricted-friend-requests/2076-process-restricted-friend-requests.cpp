
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);

        if (x == y) return;

        if (sz[x] < sz[y])
            swap(x, y);

        parent[y] = x;
        sz[x] += sz[y];
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<bool> ans;

        for (auto &req : requests) {
            int u = req[0];
            int v = req[1];

            int ru = find(u);
            int rv = find(v);

            if (ru == rv) {
                ans.push_back(true);
                continue;
            }

            bool allowed = true;

            for (auto &res : restrictions) {
                int x = find(res[0]);
                int y = find(res[1]);

                if ((x == ru && y == rv) ||
                    (x == rv && y == ru)) {
                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                unite(ru, rv);
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};
