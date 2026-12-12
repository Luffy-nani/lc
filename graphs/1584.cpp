
class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        // prims-algo

        int n = points.size();

        using T = tuple<int,int,int>;
        priority_queue<T, vector<T>, greater<T>> pq;

        vector<bool> visited(n, false);

        pq.push({0, 0, 0});

        int sum = 0;
        int count = 0;

        while(!pq.empty() && count < n) {
            auto [dis, x, idx] = pq.top();
            pq.pop();

            if(visited[idx]) continue;

            visited[idx] = true;
            sum += dis;
            count++;

            for(int i = 0; i < n; i++) {
                if(!visited[i]) {
                    int dist = abs(points[i][0] - points[idx][0]) +
                               abs(points[i][1] - points[idx][1]);

                    pq.push({dist, 0, i});
                }
            }
        }

        return sum;
    }
};
