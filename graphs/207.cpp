
class Solution {
public:
    bool canFinish(int num, vector<vector<int>>&pre) {
        int n=num;
        vector<int>inDegree(n,0);
        vector<vector<int>>graph(num);

        for(auto p:pre){
            inDegree[p[0]]++;
            graph[p[1]].push_back(p[0]);
        }

        queue<int>q;

        for(int i=0;i<n;i++){
            if(inDegree[i]==0)q.push(i);
        }

        int completed=0;

        while(!q.empty()){
            int index=q.front();
            q.pop();
            completed++;

            for(auto p:graph[index]){
                inDegree[p]--;
                if(inDegree[p]==0)q.push(p);
            }
        }

        return completed==num;
    }
};
