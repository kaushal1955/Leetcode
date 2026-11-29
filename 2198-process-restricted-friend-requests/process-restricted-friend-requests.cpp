class Solution {
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            if (sz[rootX] < sz[rootY]) swap(rootX, rootY);
            parent[rootY] = rootX;
            sz[rootX] += sz[rootY];
        }
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = find(req[0]);
            int rootV = find(req[1]);

            if (rootU == rootV) {
                ans.push_back(true);
                continue;
            }

            bool possible = true;
            for (const auto& res : restrictions) {
                int rootX = find(res[0]);
                int rootY = find(res[1]);

                if ((rootX == rootU && rootY == rootV) || 
                    (rootX == rootV && rootY == rootU)) {
                    possible = false;
                    break;
                }
            }

            if (possible) {
                unite(rootU, rootV);
            }
            ans.push_back(possible);
        }

        return ans;
    }
};