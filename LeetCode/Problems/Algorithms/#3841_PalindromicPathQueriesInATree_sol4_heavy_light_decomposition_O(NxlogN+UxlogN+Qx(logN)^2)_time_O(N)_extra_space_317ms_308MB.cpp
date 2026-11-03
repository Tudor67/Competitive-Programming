class SegmentTree{
private:
    int N;
    vector<int> tree;

    void update(int node, int l, int r, const int POS, const int VAL){
        if(l == r){
            tree[node] = VAL;
        }else{
            int mid = (l + r) / 2;
            if(POS <= mid){
                update(2 * node + 1, l, mid, POS, VAL);
            }else{
                update(2 * node + 2, mid + 1, r, POS, VAL);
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
    void reset(int newSize){
        N = newSize;
        int minLeaves = 1;
        while(minLeaves < N){
            minLeaves *= 2;
        }
        tree.assign(2 * minLeaves, 0);
    }

    void update(const int POS, const int VAL){
        update(0, 0, N - 1, POS, VAL);
    }

    int query(const int L, const int R){
        if(0 <= L && L <= R && R < N){
            return query(0, 0, N - 1, L, R);
        }
        return 0;
    }
};

class HLD{
private:
    const int N;
    vector<int> parentOf;
    vector<int> heavyOf;
    vector<int> depthOf;
    SegmentTree segTree;
    vector<int> indexOf;
    vector<int> topOf;

    int dfs1(int parent, int node, const vector<vector<int>>& G){
        int subtreeSize = 1;
        int maxChildSize = 0;
        for(int child: G[node]){
            if(child != parent){
                parentOf[child] = node;
                depthOf[child] = depthOf[node] + 1;
                int childSize = dfs1(node, child, G);
                if(maxChildSize < childSize){
                    maxChildSize = childSize;
                    heavyOf[node] = child;
                }
                subtreeSize += childSize;
            }
        }
        if(subtreeSize == 1){
            heavyOf[node] = -1;
        }
        return subtreeSize;
    }

    void dfs2(int node, vector<int>& v, const vector<vector<int>>& G){
        indexOf[node] = v.size();
        v.push_back(node);
        if(heavyOf[node] != -1){
            dfs2(heavyOf[node], v, G);
        }
        for(int child: G[node]){
            if(child != heavyOf[node] && child != parentOf[node]){
                dfs2(child, v, G);
            }
        }
    }

public:
    HLD(const vector<vector<int>>& G): N(G.size()){
        parentOf.resize(N);
        heavyOf.resize(N);
        depthOf.resize(N);
        dfs1(-1, 0, G);

        vector<int> v;
        indexOf.resize(N);
        dfs2(0, v, G);

        topOf.resize(N);
        int currTop = 0;
        for(int i = 0; i < N; ++i){
            if(i == 0 || heavyOf[v[i - 1]] != v[i]){
                currTop = v[i];
            }
            topOf[v[i]] = currTop;
        }

        segTree.reset(N);
    }

    void update(int node, int val){
        segTree.update(indexOf[node], val);
    }

    int query(int a, int b){
        int res = 0;
        while(topOf[a] != topOf[b]){
            if(depthOf[topOf[a]] < depthOf[topOf[b]]){
                swap(a, b);
            }
            res ^= segTree.query(indexOf[topOf[a]], indexOf[a]);
            a = parentOf[topOf[a]];
        }

        int l = min(indexOf[a], indexOf[b]);
        int r = max(indexOf[a], indexOf[b]);
        res ^= segTree.query(l, r);

        return res;
    }
};

class Solution {
public:
    vector<bool> palindromePath(int N, vector<vector<int>>& edges, string s, vector<string>& queries) {
        vector<vector<int>> G(N);
        for(vector<int>& edge: edges){
            int a = edge[0];
            int b = edge[1];
            G[a].push_back(b);
            G[b].push_back(a);
        }

        HLD hld(G);
        for(int node = 0; node < N; ++node){
            hld.update(node, 1 << (s[node] - 'a'));
        }

        vector<bool> res;
        for(string& query: queries){
            if(query[0] == 'u'){
                size_t aStartPos = query.find(' ') + 1;
                int a = stoi(query.substr(aStartPos));
                char c = query.back();

                hld.update(a, 1 << (c - 'a'));
            }else{
                size_t aStartPos = query.find(' ') + 1;
                size_t bStartPos = query.find(' ', aStartPos) + 1;
                int a = stoi(query.substr(aStartPos, bStartPos - aStartPos - 1));
                int b = stoi(query.substr(bStartPos));

                int abPathMask = hld.query(a, b);
                res.push_back(popcount((unsigned int)abPathMask) <= 1);
            }
        }

        return res;
    }
};