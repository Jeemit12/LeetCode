/*
You are given an integer array nums.
You must replace exactly one element in the array with any integer value in the range [-105, 105] (inclusive).
After performing this single replacement, determine the maximum possible product of any three elements at distinct indices from the modified array.
Return an integer denoting the maximum product achievable.
*/
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long mx = 0;
        long long mx2 = 0;
        for (int x : nums) {
            long long v = abs(x);
            if (v > mx) {
                mx2 = mx;
                mx = v;
            } else if (v > mx2) {
                mx2 = v;
            }
        }
        return mx * mx2 * 100000LL;
    }
};