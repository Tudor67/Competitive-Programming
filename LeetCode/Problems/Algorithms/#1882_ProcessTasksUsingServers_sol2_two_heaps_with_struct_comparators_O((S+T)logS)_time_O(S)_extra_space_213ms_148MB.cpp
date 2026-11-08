class Solution {
private:
    struct Server{
        int index;
        int weight;
        long long startTime;

        struct DecWeightDecIndexComp{
            bool operator()(const Server& LHS, const Server& RHS) const{
                return ((LHS.weight > RHS.weight) ||
                        (LHS.weight == RHS.weight && LHS.index > RHS.index));
            }
        };

        struct DecStartTimeComp{
            bool operator()(const Server& LHS, const Server& RHS) const{
                return (LHS.startTime > RHS.startTime);
            }
        };
    };

public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        const int S = servers.size();
        const int T = tasks.size();

        priority_queue<Server, vector<Server>, Server::DecWeightDecIndexComp> freeServers;
        priority_queue<Server, vector<Server>, Server::DecStartTimeComp> busyServers;
        for(int i = 0; i < S; ++i){
            freeServers.push(Server(i, servers[i], 0));
        }

        vector<int> res(T);
        long long currTime = 0;
        for(int j = 0; j < T; ++j){
            currTime = max(currTime, (long long)j);
            if(freeServers.empty()){
                currTime = max(currTime, busyServers.top().startTime);
            }

            while(!busyServers.empty() && busyServers.top().startTime <= currTime){
                freeServers.push(busyServers.top());
                busyServers.pop();
            }

            int i = freeServers.top().index;
            freeServers.pop();

            res[j] = i;
            busyServers.push(Server(i, servers[i], currTime + tasks[j]));
        }

        return res;
    }
};