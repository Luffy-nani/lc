class Solution {
public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
        vector<double> probability(n, 0.0);

        vector<vector<pair<int,double>>> adjList(n);
        for(int i=0; i<edges.size(); i++){
            adjList[edges[i][0]].push_back({edges[i][1],succProb[i]});
            adjList[edges[i][1]].push_back({edges[i][0],succProb[i]});
        }

        using T = tuple<double,int>;
        priority_queue<T> pq;

        pq.push({1.0,start_node});
        probability[start_node]=1.0;

        while(!pq.empty()){
            auto [p,node]=pq.top();
            pq.pop();

            if(p<probability[node])continue;

            if(node==end_node)return p;

            for(auto q:adjList[node]){
                if(p*q.second>probability[q.first]){
                    probability[q.first]=p*q.second;
                    pq.push({probability[q.first],q.first});
                }
            }
        }

        return 0;
    }
};
