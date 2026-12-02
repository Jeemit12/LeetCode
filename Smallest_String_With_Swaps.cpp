/*
You are given a string s, and an array of pairs of indices in the string pairs where pairs[i] = [a, b] indicates 2 indices(0-indexed) of the string.

You can swap the characters at any pair of indices in the given pairs any number of times.

Return the lexicographically smallest string that s can be changed to after using the swaps.
*/
class Solution {
private:
    vector<int> parent;

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra != rb) parent[ra] = rb;
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = (int)s.size();
        parent.resize(n);
        for (int i = 0; i < n; ++i) parent[i] = i;

        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; ++i) {
            groups[find(i)].push_back(i);
        }

        string res = s;
        for (auto& [root, idxs] : groups) {
            int charCount[26] = {0};
            for (int idx : idxs) {
                charCount[s[idx] - 'a']++;
            }
            sort(idxs.begin(), idxs.end());
            int charIdx = 0;
            for (int c = 0; c < 26; ++c) {
                while (charCount[c] > 0) {
                    res[idxs[charIdx++]] = (char)('a' + c);
                    charCount[c]--;
                }
            }
        }
        return res;
    }
};