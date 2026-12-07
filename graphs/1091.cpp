
class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        queue<pair<int,pair<int,int>>>q;
        int n=grid.size();

        if(grid[0][0]==1 || grid[n-1][n-1]==1) return -1;
        if(n==1)return 1;

        vector<vector<bool>>visited(n,vector<bool>(n,false));

        q.push({0,{0,0}});
        visited[0][0]=true;

        int dx[]={-1,-1,-1,0,0,1,1,1};
        int dy[]={-1,0,1,-1,1,-1,0,1};

        while(!q.empty()){
            auto p=q.front();
            q.pop();

            int dist=p.first;
            int x=p.second.first;
            int y=p.second.second;

            for(int k=0;k<8;k++){
                int i=x+dx[k];
                int j=y+dy[k];

                if(i<0 || i>=n || j<0 || j>=n)continue;

                if(i==n-1 && j==n-1)return dist+1;

                if(grid[i][j]==0 && !visited[i][j]){
                    visited[i][j]=true;
                    q.push({dist+1,{i,j}});
                }
            }
        }

        return -1;
    }
};
