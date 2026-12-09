class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        int n = recipes.size();

        unordered_map<string, vector<int>> adjList;
        unordered_map<string, int> recipeMap;
        vector<int> indegree(n, 0);

        for(int i = 0; i < n; i++) {
            recipeMap[recipes[i]] = i;
        }

        for(int i = 0; i < n; i++) {
            for(auto &s : ingredients[i]) {
                adjList[s].push_back(i);
                indegree[i]++;
            }
        }

        queue<string> q;

        for(auto &s : supplies) {
            q.push(s);
        }

        vector<string> ans;

        while(!q.empty()) {
            string node = q.front();
            q.pop();

            for(int p : adjList[node]) {
                indegree[p]--;

                if(indegree[p] == 0) {
                    ans.push_back(recipes[p]);
                    q.push(recipes[p]);
                }
            }
        }

        return ans;
    }
};
