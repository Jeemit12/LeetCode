/*
You are given a Directed Acyclic Graph (DAG) with n nodes labeled from ø to n - 1, represented by a 2D array edges, where edges [I] = [u¡, Vil indicates a directed edge from node u; to Vi. Each node has an associated score given in an array score, where scorel il represents the score of node i.
You must process the nodes in a valid topological order. Each node is assigned a 1-based position in the processing order.
The profit is calculated by summing up the product of each node's score and its position in the ordering.
Return the maximum possible profit achievable with an optimal topological order.
A topological order of a DAG is a linear ordering of its nodes such that for every directed edge u → v, node u comes before v in the ordering.
*/
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n);
        for (const auto& e : edges) {
            pre[e[1]] |= 1 << e[0];
        }

        vector<int> f(1 << n, -1);
        f[0] = 0;
        for (int s = 0; s < (1 << n); ++s) {
            if (f[s] == -1) {
                continue;
            }
            int pos = __builtin_popcount(s) + 1;
            for (int v = 0; v < n; ++v) {
                if (((s >> v) & 1) || (s & pre[v]) != pre[v]) {
                    continue;
                }
                int t = s | (1 << v);
                f[t] = max(f[t], f[s] + pos * score[v]);
            }
        }
        return f.back();
    }
};