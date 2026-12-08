  int n=grid.size();
        int m=grid[0].size();

        vector<vector<int>> vis(n,vector<int>(m,0));

        queue<pair<int,int>> q;

        int dr[]={-1,0,1,0};
        int dc[]={0,1,0,-1};
        int mask[]={1,2,4,8};

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if((i==0 && (grid[i][j]&1)) ||
                   (j==m-1 && (grid[i][j]&2)) ||
                   (i==n-1 && (grid[i][j]&4)) ||
                   (j==0 && (grid[i][j]&8))) {

                    if(!vis[i][j]){
                        q.push({i,j});
                        vis[i][j]=1;
                    }
                }
            }
        }

        int count=1;

        while(!q.empty()){
            int sz=q.size();

            while(sz--){
                auto [r,c]=q.front();
                q.pop();

                if(r==target[0] && c==target[1]){
                    return count;
                }

                for(int k=0;k<4;k++){
                    if(!(grid[r][c]&mask[k])) continue;

                    int nr=r+dr[k];
                    int nc=c+dc[k];

                    if(nr<0 || nr>=n || nc<0 || nc>=m) continue;
                    if(vis[nr][nc]) continue;

                    vis[nr][nc]=1;
                    q.push({nr,nc});
                }
            }

            count++;
        }

        return -1;
    }
