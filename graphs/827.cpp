class Solution {
public:
    int findParent(int x,vector<int>&parent){
         while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
    void unite(int a,int b,vector<int>&parent,vector<int>&size){
        int pa=findParent(a,parent);
        int pb=findParent(b,parent);

        if(pa==pb)return ;
        if(size[pa]>size[pb]){
            parent[pb]=pa;
            size[pa]+=size[pb];
        }
        else{
            parent[pa]=pb;
            size[pb]+=size[pa];
        }

        return ;
    }

    bool isValid(int row,int col,int n){
        return row>=0 && row<n && col>=0 && col<n;
    }
    int largestIsland(vector<vector<int>>& grid) {
        int n=grid.size();
        // brute force is traverse through every i,j of the grid if the zero is found change it to one apply bfs and get the area (idk whatev!) and then change the i,j again to zero and but the tc is O(n^4) so lets do the optimise...i think the optimise shld take o(n^2) lets see

        
        // step-1:Create the components

        vector<int>parent(n*n);
        vector<int>size(n*n,1);

        for(int i=0;i<n*n;i++)parent[i]=i;
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==0)continue;
                int dx[]={-1,0,1,0};
                int dy[]={0,1,0,-1};

                for(int k=0;k<4;k++){
                    int nr=i+dx[k];
                    int nc=j+dy[k];

                    if(isValid(nr,nc,n) && grid[nr][nc]){
                        int node=i*n+j;
                        int adjNode=nr*n+nc;
                        unite(node,adjNode,parent,size);
                    }
                }
            }
        }

       // step-2: now traverse every grid and then check if we change it 1 then how much will the size increases
        int ans=INT_MIN;
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==0){
                    int s=1;
                    set<int>storeParents;

                    int dx[]={-1,0,1,0};
                    int dy[]={0,1,0,-1};

                    for(int k=0;k<4;k++){
                        int ni=i+dx[k];
                        int nj=j+dy[k];

                        if(isValid(ni,nj,n)){
                            if(grid[ni][nj]==1)storeParents.insert(findParent(ni*n+nj,parent));
                        }
                    }

                    for(auto it:storeParents){
                        s+=size[it];
                    }

                    ans=max(ans,s);

                }

            }
        }


        for(int i=0;i<n*n;i++){
            if(grid[i/n][i%n]==1){
                ans=max(ans,size[findParent(i,parent)]);
            }
        }

        return ans;


    }
};
