class Solution {
private:
    void dfs(int node, map<int, vector<int>>& nxt, vector<vector<int>>& arrangement){
        while(!nxt[node].empty()){
            int nextNode = nxt[node].back();
            nxt[node].pop_back();
            dfs(nextNode, nxt, arrangement);
            arrangement.push_back({node, nextNode});
        }
    }

public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        map<int, vector<int>> nxt;
        map<int, int> inDegree;
        for(vector<int>& p: pairs){
            int a = p[0];
            int b = p[1];
            nxt[a].push_back(b);
            inDegree[b] += 1;
        }

        int srcNode = nxt.begin()->first;
        for(auto& [node, nextNodes]: nxt){
            int nodeOutDegree = nextNodes.size();
            int nodeInDegree = inDegree[node];
            if(nodeOutDegree > nodeInDegree){
                srcNode = node;
                break;
            }
        }

        vector<vector<int>> arrangement;
        arrangement.reserve(pairs.size());
        dfs(srcNode, nxt, arrangement);

        reverse(arrangement.begin(), arrangement.end());

        return arrangement;
    }
};