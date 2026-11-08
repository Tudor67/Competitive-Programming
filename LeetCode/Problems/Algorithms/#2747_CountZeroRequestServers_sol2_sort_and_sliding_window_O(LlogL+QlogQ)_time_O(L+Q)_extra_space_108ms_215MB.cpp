class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        const int L = logs.size();
        const int Q = queries.size();

        // sort logs
        vector<array<int, 2>> sortedLogs(L);
        for(int i = 0; i < L; ++i){
            sortedLogs[i] = {logs[i][0], logs[i][1]};
        }

        sort(sortedLogs.begin(), sortedLogs.end(),
             [](const array<int, 2>& LHS, const array<int, 2>& RHS){
                return (LHS[1] < RHS[1]);
             });

        // sort queries
        vector<int> p(Q);
        iota(p.begin(), p.end(), 0);
        sort(p.begin(), p.end(),
             [&](int lhs, int rhs){
                return (queries[lhs] < queries[rhs]);
             });
        
        // answer the sorted queries
        vector<int> res(Q);
        int l = 0;
        int r = 0;
        unordered_map<int, int> freq;
        for(int queryIndex: p){
            int queryTime = queries[queryIndex];
            while(r < L && sortedLogs[r][1] <= queryTime){
                freq[sortedLogs[r][0]] += 1;
                r += 1;
            }
            while(l < r && sortedLogs[l][1] < queryTime - x){
                int server = sortedLogs[l][0];
                if(freq[server] == 1){
                    freq.erase(server);
                }else{
                    freq[server] -= 1;
                }
                l += 1;
            }
            res[queryIndex] = n - (int)freq.size();
        }

        return res;
    }
};