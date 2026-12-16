/*
You are given an integer array nums.
You are allowed to replace at most one element in the array with any other integer value of your choice.
Return the length of the longest non-decreasing subarray that can be obtained after pertorming at most one replacement.
An array is said to be non-decreasing if each element is greater than or equal to its previous one (if it exists).
*/
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int ans = 1, pre = 0;
        int l = 0;
        while (l < n) {
            int r = l;
            while (r + 1 < n && nums[r] <= nums[r + 1]) {
                ++r;
            }
            int len = r - l + 1;
            ans = max(ans, min(n, len + 1));
            if (l > 0 && (pre == 1 || len == 1 || nums[l - 2] <= nums[l] ||
                          nums[l - 1] <= nums[l + 1])) {
                ans = max(ans, pre + len);
            }
            pre = len;
            l = r + 1;
        }
        return ans;
    }
};