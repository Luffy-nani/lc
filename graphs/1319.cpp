
class Solution {
public:
    int findParent(int i, vector<int>& parent) {
        if(parent[i] == i) return i;

        parent[i] = findParent(parent[i], parent);
        return parent[i];
    }

    void unite(int a, int b, vector<int>& size, vector<int>& parent,int &components) {
        int pa = findParent(a, parent);
        int pb = findParent(b, parent);

        if(pa == pb) return;

        if(size[pa] > size[pb]) {
            parent[pb] = pa;
            size[pa] += size[pb];
            components--;
        }
        else {
            parent[pa] = pb;
            size[pb] += size[pa];
            components--;
        }
    }

    int makeConnected(int n, vector<vector<int>>& connections) {
        if(connections.size() < n-1) return -1;

        vector<int> parent(n);
        vector<int> size(n, 1);

        for(int i = 0; i < n; i++) parent[i] = i;

        int components=n;

        for(int i = 0; i < connections.size(); i++) {
            unite(connections[i][0], connections[i][1], size, parent,components);
            
        }
        return components-1;
    }
};
