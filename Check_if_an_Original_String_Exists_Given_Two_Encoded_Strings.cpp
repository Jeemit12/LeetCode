/*
An original string, consisting of lowercase English letters, can be encoded by the following steps:
• Arbitrarily split it into a sequence of some number of non-empty substrings.
• Arbitrarily choose some elements (possibly none) of the sequence, and replace each with its length (as a numeric string).
• Concatenate the sequence as the encoded string.
For example, one way to encode an original string
"abcdefghijklmnop" might be:
• Split it as a sequence: I"ab", "cdefghijklmn",
"o", "p"1.
• Choose the second and third elements to be replaced by their lengths, respectively. The sequence becomes ["a' , "12", "1", "p"1.
• Concatenate the elements of the sequence to get the encoded string: "ab121p".
Given two encoded strings s1 and s2, consisting of lowercase English letters and digits 1-9 (inclusive), return true if there exists an original string that could be encoded as both s1 and s2. Otherwise, return false.
Note: The test cases are generated such that the number of consecutive digits in s1 and s2 does not exceed 3.
*/
class Solution {
private:
    int f[41][41][2][1000];

public:
    bool possiblyEquals(string s1, string s2) {
        memset(f, -1, sizeof(f));
        int m = s1.size(), n = s2.size();

        function<bool(int, int, int, int)> dfs = [&](int i, int j, int which,
                                                     int rest) -> bool {
            if (f[i][j][which][rest] != -1) {
                return f[i][j][which][rest];
            }

            if (which == 0) {
                if (j == n) {
                    return f[i][j][which][rest] = (i == m && !rest);
                } else if (isalpha(s2[j])) {
                    if (!rest && i != m && isalpha(s1[i])) {
                        return f[i][j][which][rest] =
                                   (s1[i] == s2[j] ? dfs(i + 1, j + 1, 0, 0)
                                                   : false);
                    } else {
                        return f[i][j][which][rest] =
                                   (rest >= 1 ? dfs(i, j + 1, 0, rest - 1)
                                              : dfs(i, j + 1, 1, 1));
                    }
                } else {
                    int x = 0, k = j;
                    while (k < n && isdigit(s2[k])) {
                        x = x * 10 + (s2[k] - '0');
                        if ((rest >= x && dfs(i, k + 1, 0, rest - x)) ||
                            (rest < x && dfs(i, k + 1, 1, x - rest))) {
                            return f[i][j][which][rest] = true;
                        }
                        ++k;
                    }
                    return f[i][j][which][rest] = false;
                }
            } else {
                if (i == m) {
                    return f[i][j][which][rest] = (j == n && !rest);
                } else if (isalpha(s1[i])) {
                    if (!rest && j != n && isalpha(s2[j])) {
                        return f[i][j][which][rest] =
                                   (s1[i] == s2[j] ? dfs(i + 1, j + 1, 0, 0)
                                                   : false);
                    } else {
                        return f[i][j][which][rest] =
                                   (rest >= 1 ? dfs(i + 1, j, 1, rest - 1)
                                              : dfs(i + 1, j, 0, 1));
                    }
                } else {
                    int x = 0, k = i;
                    while (k < m && isdigit(s1[k])) {
                        x = x * 10 + (s1[k] - '0');
                        if ((rest >= x && dfs(k + 1, j, 1, rest - x)) ||
                            (rest < x && dfs(k + 1, j, 0, x - rest))) {
                            return f[i][j][which][rest] = true;
                        }
                        ++k;
                    }
                    return f[i][j][which][rest] = false;
                }
            }
        };

        return dfs(0, 0, 0, 0);
    }
};