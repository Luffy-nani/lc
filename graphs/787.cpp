
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        using T=tuple<int, int, int>;
        priority_queue<T, vector<T>, greater<T>> pq;

        vector<vector<pair<int,int>>> adjList(n);

        for(int i=0;i<flights.size();i++){
            adjList[flights[i][0]].push_back({flights[i][1],flights[i][2]});
        }

        vector<vector<int>>dist(n,vector<int>(k+2,INT_MAX));

        pq.push({0,src,k+1});
        dist[src][k+1]=0;

        int ans=INT_MAX;

        while(!pq.empty()){
            auto [cost,node,stops]=pq.top();
            pq.pop();

            if(cost>dist[node][stops])continue;

            if(stops==0)continue;

            for(auto q:adjList[node]){
                int newCost=cost+q.second;

                if(q.first==dst){
                    ans=min(ans,newCost);
                    continue;
                }

                if(newCost<dist[q.first][stops-1]){
                    dist[q.first][stops-1]=newCost;
                    pq.push({newCost,q.first,stops-1});
                }
            }
        }

        if(ans==INT_MAX)return -1;
        return ans;
    }
};
