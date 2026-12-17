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
        
        DSU dsu(N);
        vector<bool> res(Q);
        for(int i = 0; i < Q; ++i){
            int a = dsu.find(requests[i][0]);
            int b = dsu.find(requests[i][1]);

            bool isPossible = true;
            for(vector<int>& restriction: restrictions){
                int x = dsu.find(restriction[0]);
                int y = dsu.find(restriction[1]);
                if((a == x && b == y) ||
                   (a == y && b == x)){
                    isPossible = false;
                    break;
                }
            }

            if(isPossible){
                dsu.join(a, b);
            }
            
            res[i] = isPossible;
        }

        return res;
    }
};