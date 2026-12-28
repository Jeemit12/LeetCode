/*
You are given an integer array lights of length n, representing positions 0 through n - 1 on a road.
For each position i:
• If lightsli] = v, where v > 0, there is a working bulb at position i that illuminates every position frommax (0, i - v) tomin(n - 1, i + v), inclusive.
• If lightsIil = 0, there is no working bulb at position i.
A position is visible if it is illuminated by at least one working bulb.
You may install additional bulbs at any positions. Each additional bulb installed at position j illuminates positions from max (0, j - 1) to min(n - 1, j + 1), inclusive.
Return the minimum number of additional bulbs required to make every position on the road visible.
*/
class Solution {
public:
    int minLights(vector<int>& lights) {
        const int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            const int v = lights[i];
            if (v > 0) {
                ++diff[max(0, i - v)];
                --diff[min(n, i + v + 1)];
            }
        }
        ++diff[n];

        int isLit = 0, len = 0;
        int ans = 0;
        for (int i = 0; i <= n; ++i) {
            isLit += diff[i];

            if (isLit > 0) {
                ans += (len + 2) / 3;
                len = 0;
            } else {
                ++len;
            }
        }

        return ans;
    }
};