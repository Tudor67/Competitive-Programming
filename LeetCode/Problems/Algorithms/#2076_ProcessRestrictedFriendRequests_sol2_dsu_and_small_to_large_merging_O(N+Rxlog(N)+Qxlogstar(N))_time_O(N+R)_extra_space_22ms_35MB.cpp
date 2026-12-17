class DSU{
private:
    vector<int> size;
    vector<int> parent;

public:
    DSU(const int N){
        size.assign(N, 1);
        parent.assign(N, 0);
        iota(parent.begin(), parent.end(), 0);
    }

    int getSize(int x){
        return size[find(x)];
    }

    int find(int x){
        if(parent[x] != x){
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void join(int x, int y){
        int xRoot = find(x);
        int yRoot = find(y);
        if(xRoot == yRoot){
            return;
        }
        if(size[xRoot] > size[yRoot]){
            swap(xRoot, yRoot);
        }
        parent[xRoot] = yRoot;
        size[yRoot] += size[xRoot];
    }
};

class Solution {
public:
    vector<bool> friendRequests(int N, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        const int R = restrictions.size();
        const int Q = requests.size();

        vector<unordered_set<int>> ban(N);
        for(vector<int>& restriction: restrictions){
            int x = restriction[0];
            int y = restriction[1];
            ban[x].insert(y);
            ban[y].insert(x);
        }
        
        DSU dsu(N);
        vector<bool> res(Q);
        for(int i = 0; i < Q; ++i){
            int a = dsu.find(requests[i][0]);
            int b = dsu.find(requests[i][1]);

            if(a == b){
                res[i] = true;
            }else if(ban[a].contains(b)){
                res[i] = false;
            }else{
                if(dsu.getSize(a) > dsu.getSize(b)){
                    swap(a, b);
                }

                for(int x: ban[a]){
                    ban[b].insert(x);
                    ban[x].erase(a);
                    ban[x].insert(b);
                }
                ban[a].clear();

                dsu.join(a, b);

                res[i] = true;
            }
        }

        return res;
    }
};