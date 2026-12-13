/*
You are given a O-indexed string s that has lowercase English letters in its even indices and digits in its odd indices.
You must perform an operation shift (c, x), where c is a character and x is a digit, that returns the xth character after c.
• For example, shift ('a', 5) = 'f' and
shift ('x', 0) = 'x'.
For every odd index i, you want to replace the digit slil with the result of the shift (sli-1l, slil) operation.
Returns after replacing all digits. It is guaranteed that shift (sli-11, slil) will never exceed 'z'.
Note that shift (c, x) is not a preloaded function, but an operation to be implemented as part of the solution.
*/
class Solution {
public:
    string replaceDigits(string s) {
        int n = s.size();
        for (int i = 1; i < n; i += 2) {
            s[i] = s[i - 1] + (s[i] - '0');
        }
        return s;
    }
};
