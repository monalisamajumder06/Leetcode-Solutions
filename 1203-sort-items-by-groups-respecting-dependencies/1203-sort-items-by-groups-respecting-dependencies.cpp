
class Solution {
public:
    vector<int> topSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        vector<int> ans;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for (int adjNode : adj[node]) {
                indegree[adjNode]--;

                if (indegree[adjNode] == 0)
                    q.push(adjNode);
            }
        }

        if (ans.size() != indegree.size())
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(m);
        vector<int> groupIndegree(m, 0);

        // Build graphs
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sorting
        vector<int> groupOrder = topSort(groupAdj, groupIndegree);
        vector<int> itemOrder = topSort(itemAdj, itemIndegree);

        if (groupOrder.empty() || itemOrder.empty())
            return {};

        // Store items according to their groups
        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        // Construct final answer using group order
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
