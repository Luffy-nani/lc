class Solution {
public:
    int largestInteger(vector<int>& nums, int k) {
        unordered_map<int,int>freq;


        if(nums.size()==k){
            int num=*max_element(nums.begin(),nums.end());
            return num;
        }


        for(int i=0;i<nums.size();i++)freq[nums[i]]++;

                if(k==1){
            int ans=INT_MIN;
            for(int i=0;i<nums.size();i++){
                if(freq[nums[i]]==1 && ans<nums[i])ans=nums[i];
            }

            if(ans==INT_MIN)return -1;
            else return ans;
        }
        int x=freq[nums[0]];
        int y=freq[nums[nums.size()-1]];

        if(x==1 && (nums[0]>=nums[nums.size()-1]|| y>1))return nums[0];
        else if(y==1 && (nums[nums.size()-1]>nums[0]|| x>1))return nums[nums.size()-1];
        else return -1;
    }
};