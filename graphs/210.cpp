class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& pre) {
        // topological sort using bfs
        vector<int>inDegree(numCourses,0);
        vector<vector<int>>adjList(numCourses);

        for(int i=0;i<pre.size();i++){
            adjList[pre[i][1]].push_back(pre[i][0]);
            inDegree[pre[i][0]]++;
        }

        queue<int>q;

        for(int i=0;i<numCourses;i++){
            if(inDegree[i]==0)q.push(i);
        }

        vector<int>ans;

        while(!q.empty()){
            int node=q.front();
            q.pop();

            ans.push_back(node);

            for(int p:adjList[node]){
                inDegree[p]--;
                if(inDegree[p]==0)q.push(p);
            }
        }

        if(ans.size()==numCourses)return ans;
        else return {};
    }
};
