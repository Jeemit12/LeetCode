/*
You are given a string s consisting of lowercase English letters.

You must repeatedly perform the following operation while the string s has at least two consecutive characters:

Remove the leftmost pair of adjacent characters in the string that are consecutive in the alphabet, in either order (e.g., 'a' and 'b', or 'b' and 'a').
Shift the remaining characters to the left to fill the gap.
Return the resulting string after no more operations can be performed.

Note: Consider the alphabet as circular, thus 'a' and 'z' are consecutive.
*/
class Solution {
public:
    string resultingString(string s) {
        string st;
        for (char c : s) {
            if (!st.empty()) {
                int d = abs(st.back() - c);
                if (d == 1 || d == 25) {
                    st.pop_back();
                    continue;
                }
            }
            st.push_back(c);
        }
        return st;
    }
};













