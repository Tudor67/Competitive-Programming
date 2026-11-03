class Solution {
public:
    int shortestPath(int N, vector<vector<int>>& edges, string labels, int k) {
        const long long INF = LLONG_MAX;

        vector<vector<pair<int, int>>> G(N);
        for(vector<int>& edge: edges){
            int a = edge[0];
            int b = edge[1];
            int w = edge[2];
            G[a].push_back({w, b});
        }

        using State = array<long long, 3>;
        set<State> statesSet;
        vector<vector<long long>> minCost(N, vector<long long>(k + 1, INF));
        minCost[0][1] = 0;
        statesSet.insert({minCost[0][1], 0, 1});

        while(!statesSet.empty()){
            auto [_, currNode, currCons] = *statesSet.begin();
            statesSet.erase(statesSet.begin());

            if(currNode == N - 1){
                return minCost[currNode][currCons];
            }

            for(auto& [w, nextNode]: G[currNode]){
                long long nextCost = minCost[currNode][currCons] + w;
                long long nextCons = (labels[currNode] == labels[nextNode] ? currCons + 1 : 1);
                if(nextCons <= k && minCost[nextNode][nextCons] > nextCost){
                    statesSet.erase({minCost[nextNode][nextCons], nextNode, nextCons});
                    minCost[nextNode][nextCons] = nextCost;
                    statesSet.insert({minCost[nextNode][nextCons], nextNode, nextCons});
                }
            }
        }

        return -1;
    }
};