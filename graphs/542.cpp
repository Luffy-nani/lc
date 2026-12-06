class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        queue<pair<pair<int,int>,int>> q;

        int n = mat.size();
        int m = mat[0].size();

        vector<vector<bool>> visited(n, vector<bool>(m, false));

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {
                if(mat[i][j] == 0) {
                    q.push({{i,j},0});
                    visited[i][j] = true;
                }
            }
        }

        vector<vector<int>> update(n, vector<int>(m));

        while(!q.empty()) {
            auto p = q.front();
            q.pop();

            int x = p.first.first;
            int y = p.first.second;
            int count = p.second;

            update[x][y] = count;

            if(x > 0 && !visited[x-1][y]) {
                visited[x-1][y] = true;
                q.push({{x-1,y},count+1});
            }

            if(y+1 < m && !visited[x][y+1]) {
                visited[x][y+1] = true;
                q.push({{x,y+1},count+1});
            }

            if(y > 0 && !visited[x][y-1]) {
                visited[x][y-1] = true;
                q.push({{x,y-1},count+1});
            }

            if(x+1 < n && !visited[x+1][y]) {
                visited[x+1][y] = true;
                q.push({{x+1,y},count+1});
            }
        }

        return update;
    }
};
