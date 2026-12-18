class Solution {
public:
    vector<int> sortItems(int N, int M, vector<int>& originalGroupOf, vector<vector<int>>& beforeItems) {
        // Step 1: each node with (originalGroupOf[node] == -1) should be seen as a node of a separate group
        //         create new group for each node with (originalGroupOf[node] == -1)
        int lastNewGroup = M - 1;
        vector<int> groupOf = originalGroupOf;
        for(int currNode = 0; currNode < N; ++currNode){
            if(groupOf[currNode] == -1){
                lastNewGroup += 1;
                groupOf[currNode] = lastNewGroup;
            }
        }

        // Step 2: top sort groups
        const int TOTAL_GROUPS = lastNewGroup + 1;
        vector<vector<int>> G(TOTAL_GROUPS);
        vector<int> inDegree(TOTAL_GROUPS);
        for(int currNode = 0; currNode < N; ++currNode){
            for(int prevNode: beforeItems[currNode]){
                int g1 = groupOf[prevNode];
                int g2 = groupOf[currNode];
                if(g1 != g2){
                    G[g1].push_back(g2);
                    inDegree[g2] += 1;
                }
            }
        }

        queue<int> q;
        for(int g = 0; g < TOTAL_GROUPS; ++g){
            if(inDegree[g] == 0){
                q.push(g);
            }
        }

        vector<int> groupsTopSort;
        while(!q.empty()){
            int currGroup = q.front();
            q.pop();

            groupsTopSort.push_back(currGroup);

            for(int nextGroup: G[currGroup]){
                inDegree[nextGroup] -= 1;
                if(inDegree[nextGroup] == 0){
                    q.push(nextGroup);
                }
            }
        }

        if((int)groupsTopSort.size() != TOTAL_GROUPS){
            return {};
        }

        // Step 3: top sort original nodes (guided by the groupsTopSort)
        G.assign(N, {});
        inDegree.assign(N, 0);
        for(int currNode = 0; currNode < N; ++currNode){
            for(int prevNode: beforeItems[currNode]){
                G[prevNode].push_back(currNode);
                inDegree[currNode] += 1;
            }
        }

        vector<queue<int>> qs(TOTAL_GROUPS);
        for(int currNode = 0; currNode < N; ++currNode){
            if(inDegree[currNode] == 0){
                qs[groupOf[currNode]].push(currNode);
            }
        }

        vector<int> originalTopSort;
        for(int currGroup: groupsTopSort){
            while(!qs[currGroup].empty()){
                int currNode = qs[currGroup].front();
                qs[currGroup].pop();

                originalTopSort.push_back(currNode);
                
                for(int nextNode: G[currNode]){
                    inDegree[nextNode] -= 1;
                    if(inDegree[nextNode] == 0){
                        qs[groupOf[nextNode]].push(nextNode);
                    }
                }
            }
        }

        if((int)originalTopSort.size() != N){
            return {};
        }
        
        return originalTopSort;
    }
};