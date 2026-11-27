// 解法一：反复扫描删除入度为 0 的课程，时间 O(V·(V+E))，空间 O(V+E)
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<int> indegree(numCourses, 0);
        for (auto& p : prerequisites) ++indegree[p[0]];   // p = {课程, 先修课}
        int left = numCourses;
        bool progress = true;
        while (progress) {
            progress = false;
            for (int c = 0; c < numCourses; ++c) {
                if (indegree[c] != 0) continue;           // 还没解锁，或者已经修过
                indegree[c] = -1;                         // 固定成已修，防止下一轮重复计数
                --left;
                progress = true;
                for (auto& p : prerequisites) {
                    if (p[1] == c) --indegree[p[0]];      // c 修完，它的后继入度减一
                }
            }
        }
        return left == 0;   // 还有课没修掉，说明它们互相等待成环
    }
};
