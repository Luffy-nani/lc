class Solution {
public:
    void dfs(vector<vector<int>>& adjList, vector<bool>& visited, int node) {
        visited[node] = true;

        for(auto it : adjList[node]) {
            if(!visited[it]) {
                dfs(adjList, visited, it);
            }
        }
    }

    int makeConnected(int n, vector<vector<int>>& connections) {
        if(n-1 > connections.size()) return -1;

        vector<bool> visited(n, false);
        vector<vector<int>> adjList(n);

        for(int i = 0; i < connections.size(); i++) {
            adjList[connections[i][0]].push_back(connections[i][1]);
            adjList[connections[i][1]].push_back(connections[i][0]);
        }

        int count = 0;

        for(int i = 0; i < n; i++) {
            if(!visited[i]) {
                dfs(adjList, visited, i);
                count++;
            }
        }

        return count-1;
    }
};
