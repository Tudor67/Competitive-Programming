class Solution {
private:
    struct Server{
        int id;
        int availableTime;

        struct DecAvailableTimeComp{
            bool operator()(const Server& LHS, const Server& RHS) const{
                return (LHS.availableTime > RHS.availableTime);
            }
        };
    };

public:
    vector<int> busiestServers(int K, vector<int>& arrival, vector<int>& load) {
        const int R = arrival.size();

        set<int> freeServerIdsSet;
        priority_queue<Server, vector<Server>, Server::DecAvailableTimeComp> busyServersHeap;
        for(int serverId = 0; serverId < K; ++serverId){
            freeServerIdsSet.insert(serverId);
        }

        vector<int> reqCount(K);
        for(int reqIndex = 0; reqIndex < R; ++reqIndex){
            int reqStartTime = arrival[reqIndex];
            int reqEndTime = reqStartTime + load[reqIndex];

            while(!busyServersHeap.empty() && busyServersHeap.top().availableTime <= reqStartTime){
                freeServerIdsSet.insert(busyServersHeap.top().id);
                busyServersHeap.pop();
            }

            if(!freeServerIdsSet.empty()){
                auto it = freeServerIdsSet.lower_bound(reqIndex % K);
                if(it == freeServerIdsSet.end()){
                    it = freeServerIdsSet.begin();
                }
                int serverId = *it;
                freeServerIdsSet.erase(it);
                reqCount[serverId] += 1;
                busyServersHeap.push(Server{serverId, reqEndTime});
            }
        }

        vector<int> busiestServers;
        int maxReqCount = *max_element(reqCount.begin(), reqCount.end());
        for(int serverId = 0; serverId < K; ++serverId){
            if(reqCount[serverId] == maxReqCount){
                busiestServers.push_back(serverId);
            }
        }

        return busiestServers;
    }
};