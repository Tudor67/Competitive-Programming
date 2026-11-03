template<typename T, typename OpType>
class SegmentTree{
private:
    const int N;
    const T IDENTITY_ELEM;
    const OpType AGGREGATE_FUNCTION;
    vector<T> tree;

    void update(int node, int l, int r, const int POS, const T VAL){
        if(l == r){
            tree[node] = VAL;
        }else{
            int mid = (l + r) / 2;
            if(POS <= mid){
                update(2 * node + 1, l, mid, POS, VAL);
            }else{
                update(2 * node + 2, mid + 1, r, POS, VAL);
            }
            tree[node] = AGGREGATE_FUNCTION(tree[2 * node + 1], tree[2 * node + 2]);
        }
    }

    T query(int node, int l, int r, const int L, const int R){
        if(R < l || r < L){
            return IDENTITY_ELEM;
        }
        if(L <= l && r <= R){
            return tree[node];
        }
        int mid = (l + r) / 2;
        return AGGREGATE_FUNCTION(query(2 * node + 1, l, mid, L, R),
                                  query(2 * node + 2, mid + 1, r, L, R));
    }

public:
    SegmentTree(const int N, const T IDENTITY_ELEM, const OpType AGGREGATE_FUNCTION):
                N(N), IDENTITY_ELEM(IDENTITY_ELEM), AGGREGATE_FUNCTION(AGGREGATE_FUNCTION){
        int minLeaves = 1;
        while(minLeaves < N){
            minLeaves *= 2;
        }
        tree.assign(2 * minLeaves, IDENTITY_ELEM);
    }

    void update(const int POS, const T VAL){
        update(0, 0, N - 1, POS, VAL);
    }

    T query(const int L, const int R){
        return query(0, 0, N - 1, L, R);
    }

    T query(const int POS){
        return query(0, 0, N - 1, POS, POS);
    }
};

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
        
        auto minFunction = [](pair<int, int> a, pair<int, int> b) -> pair<int, int> { return min(a, b); };
        SegmentTree<pair<int, int>, decltype(minFunction)> minTree(eln.size(), {INT_MAX, INT_MAX}, minFunction);
        for(int i = 0; i < (int)eln.size(); ++i){
            minTree.update(i, eln[i]);
        }

        auto xorFunction = [](int a, int b) -> int { return (a ^ b); };
        SegmentTree<int, decltype(xorFunction)> xorTree(eln.size() + 1, 0, xorFunction);
        for(int node = 0; node < N; ++node){
            int mask = (1 << (s[node] - 'a'));
            xorTree.update(firstPosOf[node], mask);
            xorTree.update(lastPosOf[node] + 1, mask);
        }

        vector<bool> res;
        for(string& query: queries){
            if(query[0] == 'u'){
                size_t aStartPos = query.find(' ') + 1;
                int a = stoi(query.substr(aStartPos));
                char c = query.back();

                int aOldMask = (1 << (s[a] - 'a'));
                int aNewMask = (1 << (c - 'a'));

                xorTree.update(firstPosOf[a], xorTree.query(firstPosOf[a]) ^ aOldMask ^ aNewMask);
                xorTree.update(lastPosOf[a] + 1, xorTree.query(lastPosOf[a] + 1) ^ aOldMask ^ aNewMask);

                s[a] = c;
            }else{
                size_t aStartPos = query.find(' ') + 1;
                size_t bStartPos = query.find(' ', aStartPos) + 1;
                int a = stoi(query.substr(aStartPos, bStartPos - aStartPos - 1));
                int b = stoi(query.substr(bStartPos));

                int l = min(firstPosOf[a], firstPosOf[b]);
                int r = max(firstPosOf[a], firstPosOf[b]);
                int lca = minTree.query(l, r).second;
                int lcaMask = (1 << (s[lca] - 'a'));

                int aToRootPathMask = xorTree.query(0, firstPosOf[a]);
                int bToRootPathMask = xorTree.query(0, firstPosOf[b]);

                int abPathMask = aToRootPathMask ^ bToRootPathMask ^ lcaMask;
                res.push_back(popcount((unsigned int)abPathMask) <= 1);
            }
        }

        return res;
    }
};