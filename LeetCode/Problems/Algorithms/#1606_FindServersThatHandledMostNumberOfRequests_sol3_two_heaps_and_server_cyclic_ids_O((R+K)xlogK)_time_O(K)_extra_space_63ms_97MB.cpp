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

        priority_queue<int, vector<int>, greater<int>> freeServerCyclicIds;
        priority_queue<Server, vector<Server>, Server::DecAvailableTimeComp> busyServers;
        for(int serverId = 0; serverId < K; ++serverId){
            freeServerCyclicIds.push(serverId);
        }

        vector<int> reqCount(K);
        for(int reqIndex = 0; reqIndex < R; ++reqIndex){
            int reqStartTime = arrival[reqIndex];
            int reqEndTime = reqStartTime + load[reqIndex];

            while(!busyServers.empty() && busyServers.top().availableTime <= reqStartTime){
                int serverId = busyServers.top().id;
                busyServers.pop();
                int serverCyclicId = (reqIndex / K) * K + serverId;
                if(serverCyclicId < reqIndex){
                    serverCyclicId += K;
                }
                freeServerCyclicIds.push(serverCyclicId);
            }

            if(!freeServerCyclicIds.empty()){
                int serverId = freeServerCyclicIds.top() % K;
                freeServerCyclicIds.pop();
                reqCount[serverId] += 1;
                busyServers.push(Server{serverId, reqEndTime});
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