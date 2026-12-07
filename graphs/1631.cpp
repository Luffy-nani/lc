
class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        using T=tuple<int,int,int>;
        priority_queue<T, vector<T>, greater<T>> pq;

        int n=heights.size();
        int m=heights[0].size();

        vector<vector<int>>dist(n,vector<int>(m,INT_MAX));

        pq.push({0,0,0});
        dist[0][0]=0;

        int dx[]={1,0,-1,0};
        int dy[]={0,1,0,-1};

        while(!pq.empty()){
            auto [diff,x,y]=pq.top();
            pq.pop();

            if(diff>dist[x][y])continue;

            if(x==n-1 && y==m-1)return diff;

            for(int k=0;k<4;k++){
                int i=x+dx[k];
                int j=y+dy[k];

                if(i<0 || j<0 || i>=n || j>=m)continue;

                int d=max(diff,abs(heights[i][j]-heights[x][y]));

                if(d<dist[i][j]){
                    dist[i][j]=d;
                    pq.push({d,i,j});
                }
            }
        }

        return -1;
    }
};
