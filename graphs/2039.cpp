
class Solution {
public:
    int networkBecomesIdle(vector<vector<int>>& edges, vector<int>& patience) {
        int n=patience.size();

        vector<int>dist(n,-1);
        vector<vector<int>>adjList(n);

        for(int i=0;i<edges.size();i++){
            adjList[edges[i][0]].push_back(edges[i][1]);
            adjList[edges[i][1]].push_back(edges[i][0]);
        }

        // Step 1: BFS

        queue<int>q;
        q.push(0);
        dist[0]=0;

        while(!q.empty()){
            int node=q.front();
            q.pop();

            for(auto it:adjList[node]){
                if(dist[it]==-1){
                    dist[it]=dist[node]+1;
                    q.push(it);
                }
            }
        }

        // Step 2: Calculate when network becomes idle

        int max_time=0;

        for(int i=1;i<n;i++){
            int reach=2*dist[i];

            int lastSend=((reach-1)/patience[i])*patience[i];

            int finalTime=lastSend+reach+1;

            max_time=max(max_time,finalTime);
        }

        return max_time;
    }
};
