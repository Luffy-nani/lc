class Solution {
public:
    int findParent(vector<int>& parent, int x) {
        while(parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();

        vector<int> parent(n);
        for(int i = 0; i < n; i++) parent[i] = i;

        unordered_map<int,int> row;
        unordered_map<int,int> col;

        int components = n;

        for(int i = 0; i < n; i++) {
            int r = stones[i][0];
            int c = stones[i][1];

            if(row.find(r) != row.end()) {
                int pa = findParent(parent, i);
                int pb = findParent(parent, row[r]);

                if(pa != pb) {
                    parent[pa] = pb;
                    components--;
                }
            }
            else {
                row[r] = i;
            }

            if(col.find(c) != col.end()) {
                int pa = findParent(parent, i);
                int pb = findParent(parent, col[c]);

                if(pa != pb) {
                    parent[pa] = pb;
                    components--;
                }
            }
            else {
                col[c] = i;
            }
        }

        return n - components;
    }
};
