/*
You are given two strings s and t consisting of lowercase English letters.
You may choose at most one index in s and replace the character at that index with any lowercase English letter.
Return true if it is possible to make s a subsequence of t; otherwise, return false.
*/
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) {
            return false;
        }

        int a = -1;
        int b = -1;

        for (char ch : s) {
            while (b + 1 < m && t[b + 1] != ch) {
                b++;
            }
            b = min(a + 1, b + 1);

            while (a + 1 < m && t[a + 1] != ch) {
                a++;
            }
            a++;

            if (b >= m) {
                return false;
            }
        }

        return true;
    }
};
