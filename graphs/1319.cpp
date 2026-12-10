class Solution {
public:
    int find(vector<int>& parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    int makeConnected(int n, vector<vector<int>>& connections) {
        if (connections.size() < n - 1) return -1;

        vector<int> parent(n);
        for (int i = 0; i < n; i++) parent[i] = i;

        int components = n;
        for (auto& c : connections) {
            int a = find(parent, c[0]);
            int b = find(parent, c[1]);
            if (a != b) {
                parent[a] = b;
                components--;
            }
        }

        return components - 1;
    }
};
