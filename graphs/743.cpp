class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<int>dist(n+1,INT_MAX);
        using T=tuple <int,int>;
        priority_queue<T,vector<T>,greater<T>>pq;
        
        vector<vector<pair<int,int>>>adjList(n+1);
        for(int i=0;i<times.size();i++){
            adjList[times[i][0]].push_back({times[i][1],times[i][2]});
        }

        pq.push({0,k});
        dist[k]=0;

        while(!pq.empty()){
            auto [time,node]=pq.top();
            pq.pop();

            if(time>dist[node])continue;

            for(auto &p:adjList[node]){
                if(dist[p.first]>p.second+time){
                    dist[p.first]=p.second+time;
                    pq.push({dist[p.first],p.first});
                }
            }

        }

        int ans=0;
        for(int i=1;i<=n;i++){
            if(dist[i]==INT_MAX)return -1;
            ans=max(ans,dist[i]);
        }

        return ans;
    }
};
