
class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<pair<int,int>>>adjList(n);

        for(int i=0;i<edges.size();i++){
            adjList[edges[i][0]].push_back({edges[i][1],edges[i][2]});
            adjList[edges[i][1]].push_back({edges[i][0],edges[i][2]});
        }

        using T=tuple<int,int>;
        int node=-1;
        int z=INT_MAX;

        for(int i=0;i<n;i++){
            priority_queue<T,vector<T>,greater<T>>pq;

            vector<int>dist(n,INT_MAX);

            pq.push({0,i});
            dist[i]=0;

            int count=0;

            while(!pq.empty()){
                auto [cost,u]=pq.top();
                pq.pop();

                if(cost>dist[u])continue;
                if(cost>distanceThreshold)break;

                if(u!=i)count++;

                for(auto p:adjList[u]){
                    int newCost=cost+p.second;

                    if(newCost<dist[p.first] && newCost<=distanceThreshold){
                        dist[p.first]=newCost;
                        pq.push({newCost,p.first});
                    }
                }
            }

            if(count<=z){
                z=count;
                node=i;
            }
        }

        return node;
    }
};
