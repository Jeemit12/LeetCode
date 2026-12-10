/*
You are given a O-indexed array nums that consists of n distinct positive integers. Apply m operations to this array, where in the ith operation you replace the number operations [i][0] with operations[i][1].
It is guaranteed that in the ith operation:
• operations[i][0] exists in nums.
• operations [i][1] does not exist in nums.
Return the array obtained after applying all the operations.
*/
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int, int> pos;
        for (int i = 0; i < n; ++i) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            int x = op[0], y = op[1];
            int index = pos[x];
            nums[index] = y;
            pos.erase(x);
            pos[y] = index;
        }

        return nums;
    }
};