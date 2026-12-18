class Solution {
private:
    using Graph = vector<vector<int>>;

    void dfs(int node, vector<bool>& vis, vector<int>& ccNodes, const Graph& G){
        if(vis[node]){
            return;
        }
        vis[node] = true;
        ccNodes.push_back(node);
        for(int nextNode: G[node]){
            dfs(nextNode, vis, ccNodes, G);
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        const int N = s.length();

        Graph G(N);
        for(vector<int>& edge: pairs){
            int a = edge[0];
            int b = edge[1];
            G[a].push_back(b);
            G[b].push_back(a);
        }

        vector<bool> vis(N, false);
        for(int startNode = 0; startNode < N; ++startNode){
            if(!vis[startNode]){
                vector<int> ccNodes;
                dfs(startNode, vis, ccNodes, G);

                const int C = ccNodes.size();
                vector<char> ccValues(C);
                for(int i = 0; i < C; ++i){
                    ccValues[i] = s[ccNodes[i]];
                }

                sort(ccNodes.begin(), ccNodes.end());
                sort(ccValues.begin(), ccValues.end());

                for(int i = 0; i < C; ++i){
                    s[ccNodes[i]] = ccValues[i];
                }
            }
        }

        return s;
    }
};