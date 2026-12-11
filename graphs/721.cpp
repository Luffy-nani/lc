
class Solution {
public:
    int findParent(int x,vector<int>&parent){
        while(parent[x]!=x){
            parent[x]=parent[parent[x]];
            x=parent[x];
        }
        return x;
    }

    void unite(int a,int b,vector<int>&parent,vector<int>&size){
        int pa=findParent(a,parent);
        int pb=findParent(b,parent);

        if(pa==pb)return;

        if(size[pa]>size[pb]){
            parent[pb]=pa;
            size[pa]+=size[pb];
        }
        else{
            parent[pa]=pb;
            size[pb]+=size[pa];
        }
    }

    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n=accounts.size();

        unordered_map<string,int> index;

        vector<int>parent(n);
        vector<int>size(n,1);

        for(int i=0;i<n;i++)parent[i]=i;

        // Step 1: Connect accounts having common emails

        for(int i=0;i<n;i++){
            for(int j=1;j<accounts[i].size();j++){
                string s=accounts[i][j];

                if(index.find(s)!=index.end()){
                    unite(index[s],i,parent,size);
                }
                else{
                    index[s]=i;
                }
            }
        }

        // Step 2: Group emails according to ultimate parent

        unordered_map<int,vector<string>> ans;

        for(auto it:index){
            string email=it.first;
            int p=findParent(it.second,parent);

            ans[p].push_back(email);
        }

        // Step 3: Construct final answer

        vector<vector<string>> res;

        for(auto &it:ans){
            int p=it.first;

            vector<string> emails=it.second;

            sort(emails.begin(),emails.end());

            vector<string> temp;
            temp.push_back(accounts[p][0]);

            for(auto &s:emails){
                temp.push_back(s);
            }

            res.push_back(temp);
        }

        return res;
    }
};
