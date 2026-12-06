class Solution {
public:
    bool check(int start,vector<vector<int>>& graph,vector<int>&colour){
         int n=graph.size();

        queue<int>q;
        q.push(start);
        colour[start]=0;

        while(!q.empty()){
            int node=q.front();
            q.pop();

            for(auto p:graph[node]){
                if(colour[p]==-1){
                    q.push(p);
                    colour[p]=!colour[node];
                }
                else{
                    if(colour[p]==colour[node])return false;
                }
            }
        }

        return true;
    }
    bool isBipartite(vector<vector<int>>& graph) {
        int n=graph.size();
        vector<int>colour(n,-1);
        for(int i=0;i<n;i++){
            if(colour[i]==-1){
                if(!check(i,graph,colour))return false;
            }
        }
        return true;
    }
};
