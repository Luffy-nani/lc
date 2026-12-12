class Solution {
public:
    bool isValid(int i, int j, int n) {
        return i >= 0 && i < n && j >= 0 && j < n;
    }
    int swimInWater(vector<vector<int>>& grid) {
        int dx[]={-1,0,1,0};
        int dy[]={0,1,0,-1};
        int n=grid.size();
        using T=tuple<int,int,int>;
        priority_queue<T,vector<T>,greater<T>>pq;

        pq.push({grid[0][0],0,0});
        vector<vector<int>>distance(n,vector<int>(n,INT_MAX));
        distance[0][0]=grid[0][0];

        while(!pq.empty()){
            auto [time,i,j]=pq.top();
            pq.pop();
            if(i==n-1 && j==n-1)return time;
            if(distance[i][j]<time)continue;
            for(int idx=0;idx<4;idx++){
                int ni=i+dx[idx];
                int nj=j+dy[idx];

                if(isValid(ni,nj,n)){
                    if(distance[ni][nj]>max(time,grid[ni][nj])){
                        distance[ni][nj]=max(time,grid[ni][nj]);
                        pq.push({distance[ni][nj], ni, nj});
                    }
                }
            }

        }
        return -1;
    }
};
