class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        const int L = logs.size();
        const int Q = queries.size();

        // Event: [time, eventType, index]
        using Event = array<int, 3>;
        enum EventType {LOG_OUT = 0, LOG_IN = 1, QUERY = 2};
        vector<Event> events(2 * L + Q);

        for(int i = 0; i < L; ++i){
            int t = logs[i][1];
            events[i] = {t, EventType::LOG_IN, i};
            events[L + i] = {t + x + 1, EventType::LOG_OUT, i};
        }

        for(int i = 0; i < Q; ++i){
            events[2 * L + i] = {queries[i], EventType::QUERY, i};
        }

        sort(events.begin(), events.end());

        vector<int> res(Q);
        unordered_map<int, int> freq;
        for(auto& [t, eventType, index]: events){
            if(eventType == EventType::LOG_IN){
                int server = logs[index][0];
                freq[server] += 1;
            }else if(eventType == EventType::LOG_OUT){
                int server = logs[index][0];
                if(freq[server] == 1){
                    freq.erase(server);
                }else{
                    freq[server] -= 1;
                }
            }else{
                res[index] = n - (int)freq.size();
            }
        }

        return res;
    }
};