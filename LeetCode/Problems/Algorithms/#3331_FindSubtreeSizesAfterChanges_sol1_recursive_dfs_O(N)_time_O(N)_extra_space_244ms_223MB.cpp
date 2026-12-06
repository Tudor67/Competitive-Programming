class Solution {
private:
    void dfs(int node, vector<vector<int>>& children, string& s, vector<int>& lastNodeOf, vector<int>& subtreeSizeOf){
        int cID = s[node] - 'a';
        int cPrevLastNode = lastNodeOf[cID];
        lastNodeOf[cID] = node;
        subtreeSizeOf[node] = 1;

        for(int child: children[node]){
            int parent = node;
            if(lastNodeOf[s[child] - 'a'] != -1){
                parent = lastNodeOf[s[child] - 'a'];
            }
            dfs(child, children, s, lastNodeOf, subtreeSizeOf);
            subtreeSizeOf[parent] += subtreeSizeOf[child];
        }

        lastNodeOf[cID] = cPrevLastNode;
    }

public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        const int N = s.length();
        const int ALPHABET_SIZE = 26;

        vector<vector<int>> children(N);
        for(int node = 1; node < N; ++node){
            children[parent[node]].push_back(node);
        }

        vector<int> lastNodeOf(ALPHABET_SIZE, -1);
        vector<int> subtreeSizeOf(N, 0);
        dfs(0, children, s, lastNodeOf, subtreeSizeOf);

        return subtreeSizeOf;
    }
};