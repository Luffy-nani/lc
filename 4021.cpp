class Solution {
public:
    int minOperations(string s) {
        int n=s.size();
        string dup=s+s;
        int ans=INT_MAX;

        for(int i=0;i<n;i++){
            int count=i;
            int left=i;
            int right=i+n-1;

            while(left<right){
                int d=abs(dup[left]-dup[right]);
                count+=min(d,26-d);

                left++;
                right--;
            }

            ans=min(ans,count);
        }

        return ans;
    }
};