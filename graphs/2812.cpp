
class Solution {
public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int n=grid.size();

        if(grid[0][0]==1 || grid[n-1][n-1]==1)return 0;

        vector<vector<int>>mat(n,vector<int>(n,-1));
        queue<pair<int,int>>q;

        // Step 1: Multi-source BFS

        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==1){
                    q.push({i,j});
                    mat[i][j]=0;
                }
            }
        }

        int dx[]={-1,0,1,0};
        int dy[]={0,1,0,-1};

        while(!q.empty()){
            auto [i,j]=q.front();
            q.pop();

            for(int idx=0;idx<4;idx++){
                int ni=i+dx[idx];
                int nj=j+dy[idx];

                if(ni>=0 && ni<n && nj>=0 && nj<n && mat[ni][nj]==-1){
                    mat[ni][nj]=mat[i][j]+1;
                    q.push({ni,nj});
                }
            }
        }

        // Step 2: Maximum bottleneck path

        using T=tuple<int,int,int>;
        priority_queue<T>pq;

        vector<vector<int>>best(n,vector<int>(n,-1));

        pq.push({mat[0][0],0,0});
        best[0][0]=mat[0][0];

        while(!pq.empty()){
            auto [score,i,j]=pq.top();
            pq.pop();

            if(score<best[i][j])continue;

            if(i==n-1 && j==n-1){
                return score;
            }

            for(int idx=0;idx<4;idx++){
                int ni=i+dx[idx];
                int nj=j+dy[idx];

                if(ni<0 || ni>=n || nj<0 || nj>=n)continue;

                int newScore=min(score,mat[ni][nj]);

                if(newScore>best[ni][nj]){
                    best[ni][nj]=newScore;
                    pq.push({newScore,ni,nj});
                }
            }
        }

        return 0;
    }
};
