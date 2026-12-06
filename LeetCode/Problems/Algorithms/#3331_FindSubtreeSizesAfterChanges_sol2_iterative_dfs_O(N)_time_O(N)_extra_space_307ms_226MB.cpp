class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        const int N = s.length();
        const int ALPHABET_SIZE = 26;

        vector<vector<int>> children(N);
        for(int node = 1; node < N; ++node){
            children[parent[node]].push_back(node);
        }

        vector<int> lastNodeOf(ALPHABET_SIZE, -1);
        vector<int> subtreeSizeOf(N, 1);
        stack<pair<int, int>> st;

        st.push({0, -1});
        while(!st.empty()){
            auto [node, charAncestor] = st.top();
            st.pop();

            if(node >= 0){
                st.push({~node, charAncestor});
                lastNodeOf[s[node] - 'a'] = node;
                for(int child: children[node]){
                    st.push({child, lastNodeOf[s[child] - 'a']});
                }
            }else{
                node = ~node;
                int newParent = parent[node];
                if(charAncestor >= 0){
                    newParent = charAncestor;
                }
                if(newParent >= 0){
                    subtreeSizeOf[newParent] += subtreeSizeOf[node];
                }
                lastNodeOf[s[node] - 'a'] = charAncestor;
            }
        }

        return subtreeSizeOf;
    }
};