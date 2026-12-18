class Solution {
private:
    void dfs(int node, vector<vector<int>>& nxt, vector<vector<int>>& arrangement){
        while(!nxt[node].empty()){
            int nextNode = nxt[node].back();
            nxt[node].pop_back();
            dfs(nextNode, nxt, arrangement);
            arrangement.push_back({node, nextNode});
        }
    }

public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        vector<int> sortedValues;
        for(vector<int>& p: pairs){
            sortedValues.push_back(p[0]);
            sortedValues.push_back(p[1]);
        }

        sort(sortedValues.begin(), sortedValues.end());
        sortedValues.resize(unique(sortedValues.begin(), sortedValues.end()) - sortedValues.begin());

        auto compress = [&](int x) -> int {
            return lower_bound(sortedValues.begin(), sortedValues.end(), x) - sortedValues.begin();
        };

        auto decompress = [&](int x) -> int {
            return sortedValues[x];
        };

        const int N = sortedValues.size();
        vector<vector<int>> nxt(N);
        vector<int> inDegree(N);
        for(vector<int>& p: pairs){
            int a = compress(p[0]);
            int b = compress(p[1]);
            nxt[a].push_back(b);
            inDegree[b] += 1;
        }

        int srcNode = compress(pairs[0][0]);
        for(int node = 0; node < N; ++node){
            int nodeOutDegree = nxt[node].size();
            int nodeInDegree = inDegree[node];
            if(nodeOutDegree > nodeInDegree){
                srcNode = node;
                break;
            }
        }

        vector<vector<int>> arrangement;
        arrangement.reserve(pairs.size());
        dfs(srcNode, nxt, arrangement);

        for(vector<int>& arr: arrangement){
            arr[0] = decompress(arr[0]);
            arr[1] = decompress(arr[1]);
        }

        reverse(arrangement.begin(), arrangement.end());

        return arrangement;
    }
};