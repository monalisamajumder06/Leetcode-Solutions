class Solution {
public:
    int majorityElement(vector<int>& nums) {
        unordered_map<int , int> freq;
        int i;
        for(i = 0 ; i < nums.size() ; i++){
            freq[nums[i]]++;
        }
        for(int i = 0 ; i<nums.size() ; i++){
            if(freq[nums[i]]>nums.size()/2){
                return nums[i];
            }
        }
        return nums[i];
    }
};