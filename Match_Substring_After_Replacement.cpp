/*
You are given two strings s and sub. You are also given a 2D character array mappings where mappings[i] = Loldi, newil indicates that you may perform the following operation any number of times:
• Replace a character old; of sub with newi.
Each character in sub cannot be replaced more than once.
Return true if it is possible to make sub a substring of s by replacing zero or more characters according to mappings. Otherwise, return false.
A substring is a contiguous non-empty sequence of characters within a string.
*/
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();
        unordered_map<char, unordered_set<char>> mapping;
        for (const auto& p : mappings) {
            mapping[p[0]].insert(p[1]);
        }
        for (int i = 0; i < n - m + 1; i++) {
            for (int j = 0; j < m; j++) {
                if (s[i + j] != sub[j] &&
                    mapping[sub[j]].find(s[i + j]) == mapping[sub[j]].end()) {
                    break;
                }
                if (j == m - 1) {
                    return true;
                }
            }
        }
        return false;
    }
};