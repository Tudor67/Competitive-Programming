class Solution {
private:
    using Graph = vector<vector<int>>;

    void eulerTour(int level, int parent, int node, vector<pair<int, int>>& eln, const Graph& G){
        eln.push_back({level, node});
        for(int child: G[node]){
            if(child != parent){
                eulerTour(level + 1, node, child, eln, G);
                eln.push_back({level, node});
            }
        }
    }

public:
    vector<bool> palindromePath(int N, vector<vector<int>>& edges, string s, vector<string>& queries) {
        Graph G(N);
        for(vector<int>& edge: edges){
            int a = edge[0];
            int b = edge[1];
            G[a].push_back(b);
            G[b].push_back(a);
        }

        vector<pair<int, int>> eln;
        eulerTour(0, 0, 0, eln, G);

        vector<int> firstPosOf(N, -1);
        vector<int> lastPosOf(N, -1);
        for(int i = 0; i < (int)eln.size(); ++i){
            int node = eln[i].second;
            if(firstPosOf[node] == -1){
                firstPosOf[node] = i;
            }
            lastPosOf[node] = i;
        }

        vector<int> delta(eln.size() + 1);
        for(int node = 0; node < N; ++node){
            int mask = (1 << (s[node] - 'a'));
            delta[firstPosOf[node]] ^= mask;
            delta[lastPosOf[node] + 1] ^= mask;
        }

        vector<bool> res;
        for(string& query: queries){
            if(query[0] == 'u'){
                size_t aStartPos = query.find(' ') + 1;
                int a = stoi(query.substr(aStartPos));
                char c = query.back();

                int aOldMask = (1 << (s[a] - 'a'));
                int aNewMask = (1 << (c - 'a'));

                delta[firstPosOf[a]] ^= aOldMask;
                delta[firstPosOf[a]] ^= aNewMask;
                delta[lastPosOf[a] + 1] ^= aOldMask;
                delta[lastPosOf[a] + 1] ^= aNewMask;

                s[a] = c;
            }else{
                size_t aStartPos = query.find(' ') + 1;
                size_t bStartPos = query.find(' ', aStartPos) + 1;
                int a = stoi(query.substr(aStartPos, bStartPos - aStartPos - 1));
                int b = stoi(query.substr(bStartPos));

                int l = min(firstPosOf[a], firstPosOf[b]);
                int r = max(firstPosOf[a], firstPosOf[b]);
                int lca = min_element(eln.begin() + l, eln.begin() + r + 1)->second;
                int lcaMask = (1 << (s[lca] - 'a'));

                int aToRootPathMask = 0;
                for(int i = 0; i <= firstPosOf[a]; ++i){
                    aToRootPathMask ^= delta[i];
                }

                int bToRootPathMask = 0;
                for(int i = 0; i <= firstPosOf[b]; ++i){
                    bToRootPathMask ^= delta[i];
                }

                int abPathMask = aToRootPathMask ^ bToRootPathMask ^ lcaMask;
                res.push_back(popcount((unsigned int)abPathMask) <= 1);
            }
        }

        return res;
    }
};