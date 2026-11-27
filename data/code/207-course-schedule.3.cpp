// 解法三：Kahn 拓扑排序，时间 O(V+E)，空间 O(V+E)
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> next(numCourses);
        vector<int> indegree(numCourses, 0);
        for (auto& p : prerequisites) {          // p = {课程, 先修课}
            next[p[1]].push_back(p[0]);
            ++indegree[p[0]];                    // 入度记在「依赖方」身上
        }
        queue<int> ready;
        for (int c = 0; c < numCourses; ++c) {
            if (indegree[c] == 0) ready.push(c); // 没有先修课的课现在就能修
        }
        int taken = 0;
        while (!ready.empty()) {
            int course = ready.front();
            ready.pop();
            ++taken;
            for (int nxt : next[course]) {
                if (--indegree[nxt] == 0) ready.push(nxt);   // 最后一门先修课修完，解锁
            }
        }
        return taken == numCourses;   // 有环时剩下的课入度永远降不到 0
    }
};
