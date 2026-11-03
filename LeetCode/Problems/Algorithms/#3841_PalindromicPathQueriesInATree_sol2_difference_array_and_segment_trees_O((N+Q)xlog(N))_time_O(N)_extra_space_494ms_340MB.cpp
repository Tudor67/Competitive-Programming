class MinSegmentTree{
private:
    const int N;
    vector<pair<int, int>> tree;

    void update(int node, int l, int r, const int POS, const pair<int, int>& VAL){
        if(l == r){
            tree[node] = VAL;
        }else{
            int mid = (l + r) / 2;
            if(POS <= mid){
                update(2 * node + 1, l, mid, POS, VAL);
            }else{
                update(2 * node + 2, mid + 1, r, POS, VAL);
            }
            tree[node] = min(tree[2 * node + 1], tree[2 * node + 2]);
        }
    }

    pair<int, int> query(int node, int l, int r, const int L, const int R){
        if(R < l || r < L){
            return {INT_MAX, INT_MAX};
        }
        if(L <= l && r <= R){
            return tree[node];
        }
        int mid = (l + r) / 2;
        return min(query(2 * node + 1, l, mid, L, R),
                   query(2 * node + 2, mid + 1, r, L, R));
    }

public:
    MinSegmentTree(const int N): N(N){
        int minLeaves = 1;
        while(minLeaves < N){
            minLeaves *= 2;
        }
        tree.assign(2 * minLeaves, {INT_MAX, INT_MAX});
    }

    void update(const int POS, const pair<int, int>& VAL){
        update(0, 0, N - 1, POS, VAL);
    }

    pair<int, int> query(const int L, const int R){
        return query(0, 0, N - 1, L, R);
    }
};

class XORSegmentTree{
private:
    const int N;
    vector<int> tree;

    void xorUpdate(int node, int l, int r, const int POS, const int VAL){
        if(l == r){
            tree[node] ^= VAL;
        }else{
            int mid = (l + r) / 2;
            if(POS <= mid){
                xorUpdate(2 * node + 1, l, mid, POS, VAL);
            }else{
                xorUpdate(2 * node + 2, mid + 1, r, POS, VAL);
            }
            tree[node] = tree[2 * node + 1] ^ tree[2 * node + 2];
        }
    }

    int query(int node, int l, int r, const int L, const int R){
        if(R < l || r < L){
            return 0;
        }
        if(L <= l && r <= R){
            return tree[node];
        }
        int mid = (l + r) / 2;
        return query(2 * node + 1, l, mid, L, R) ^
               query(2 * node + 2, mid + 1, r, L, R);
    }

public:
    XORSegmentTree(const int N): N(N){
        int minLeaves = 1;
        while(minLeaves < N){
            minLeaves *= 2;
        }
        tree.assign(2 * minLeaves, 0);
    }

    void xorUpdate(const int POS, const int VAL){
        xorUpdate(0, 0, N - 1, POS, VAL);
    }

    int query(const int L, const int R){
        return query(0, 0, N - 1, L, R);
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

        MinSegmentTree minTree(eln.size());
        for(int i = 0; i < (int)eln.size(); ++i){
            minTree.update(i, eln[i]);
        }

        XORSegmentTree xorTree(eln.size() + 1);
        for(int node = 0; node < N; ++node){
            int mask = (1 << (s[node] - 'a'));
            xorTree.xorUpdate(firstPosOf[node], mask);
            xorTree.xorUpdate(lastPosOf[node] + 1, mask);
        }

        vector<bool> res;
        for(string& query: queries){
            if(query[0] == 'u'){
                size_t aStartPos = query.find(' ') + 1;
                int a = stoi(query.substr(aStartPos));
                char c = query.back();

                int aOldMask = (1 << (s[a] - 'a'));
                int aNewMask = (1 << (c - 'a'));

                xorTree.xorUpdate(firstPosOf[a], aOldMask ^ aNewMask);
                xorTree.xorUpdate(lastPosOf[a] + 1, aOldMask ^ aNewMask);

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