
class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        const int MOD=1e9+7;

        vector<vector<pair<int,int>>>adjList(n);

        for(int i=0;i<roads.size();i++){
            adjList[roads[i][0]].push_back({roads[i][1],roads[i][2]});
            adjList[roads[i][1]].push_back({roads[i][0],roads[i][2]});
        }

        using T=pair<long long,int>;
        priority_queue<T,vector<T>,greater<T>>pq;

        vector<long long>dist(n,LLONG_MAX);
        vector<int>ways(n,0);

        dist[0]=0;
        ways[0]=1;

        pq.push({0,0});

        while(!pq.empty()){
            auto [cost,node]=pq.top();
            pq.pop();

            if(cost>dist[node])continue;

            for(auto p:adjList[node]){
                int nextNode=p.first;
                long long newCost=cost+p.second;

                if(newCost<dist[nextNode]){
                    dist[nextNode]=newCost;
                    ways[nextNode]=ways[node];
                    pq.push({newCost,nextNode});
                }
                else if(newCost==dist[nextNode]){
                    ways[nextNode]=(ways[nextNode]+ways[node])%MOD;
                }
            }
        }

        return ways[n-1];
    }
};
