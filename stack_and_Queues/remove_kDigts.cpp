class Solution {
public:
    string removeKdigits(string num, int k) {
        stack<char>st;
        string ans="";
        for(char c:num){
            while(!st.empty() && k>0 &&(st.top()-'0')>(c-'0')){
                st.pop();
                k--;
            }

            st.push(c);
        }

                while (k > 0 && !st.empty()) {
            st.pop();
            k--;
        }

        while(!st.empty()){
            ans+=st.top();st.pop();
        }
         reverse(ans.begin(),ans.end());
    int i = 0;
    while(i < ans.size() && ans[i] == '0') i++;
    ans = ans.substr(i);

    return ans.empty() ? "0" : ans;
    }
};