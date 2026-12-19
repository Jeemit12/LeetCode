/*
Given a strings and an array of strings words, determine whether s is a prefix string of words.
A strings is a prefix string of words if s can be made by concatenating the first k strings in words for some positive k no larger than words. length.
Return true if s is a prefix string of words, or false otherwise.
*/
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0;
        int n = s.size();
        for (const string& word : words) {
            for (char ch : word) {
                if (i < n && ch == s[i]) {
                    ++i;
                } else {
                    // s ended early or the current character does not match
                    return false;
                }
            }
            if (i == n) {
                // The prefix condition is satisfied
                return true;
            }
        }
        // s still has characters left after all words have been traversed
        return false;
    }
};