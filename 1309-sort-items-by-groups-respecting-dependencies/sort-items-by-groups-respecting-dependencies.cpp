class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to items with group == -1
        int totalGroups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // 2. Build item-level and group-level dependency graphs
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemGraph[prev].push_back(curr);
                itemIndegree[curr]++;

                if (group[prev] != group[curr]) {
                    groupGraph[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        // Helper lambda for Kahn's topological sort
        auto topoSort = [](const vector<vector<int>>& graph, vector<int>& indegree) {
            int size = graph.size();
            queue<int> q;
            for (int i = 0; i < size; ++i) {
                if (indegree[i] == 0) q.push(i);
            }

            vector<int> order;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                order.push_back(u);

                for (int v : graph[u]) {
                    if (--indegree[v] == 0) {
                        q.push(v);
                    }
                }
            }
            return order.size() == size ? order : vector<int>{};
        };

        // 3. Topologically sort groups and items independently
        vector<int> groupOrder = topoSort(groupGraph, groupIndegree);
        vector<int> itemOrder = topoSort(itemGraph, itemIndegree);

        if (groupOrder.empty() || itemOrder.empty()) {
            return {};
        }

        // 4. Group the sorted items and assemble the final result
        vector<vector<int>> groupedItems(totalGroups);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int grp : groupOrder) {
            for (int item : groupedItems[grp]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};