class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);

        function<int(int)> find = [&](int x) {
            return parent[x] == x ? x : parent[x] = find(parent[x]);
        };

        for (const auto& p : pairs) {
            parent[find(p[0])] = find(p[1]);
        }

        vector<vector<int>> groups(n);
        for (int i = 0; i < n; ++i) {
            groups[find(i)].push_back(i);
        }

        for (const auto& indices : groups) {
            if (indices.size() <= 1) continue;

            string chars;
            for (int idx : indices) chars.push_back(s[idx]);
            sort(chars.begin(), chars.end());

            for (size_t i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};