// 解法二：DFS 三色判环，时间 O(V+E)，空间 O(V+E)
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        next_.assign(numCourses, {});
        for (auto& p : prerequisites) next_[p[1]].push_back(p[0]);   // 先修课指向后继课
        state_.assign(numCourses, 0);   // 0 未访问，1 在当前递归路径上，2 已验证完毕
        for (int c = 0; c < numCourses; ++c) {
            if (state_[c] == 0 && hasCycle(c)) return false;
        }
        return true;
    }

private:
    vector<vector<int>> next_;
    vector<int> state_;

    bool hasCycle(int course) {
        state_[course] = 1;                       // 进入当前路径，标灰
        for (int nxt : next_[course]) {
            if (state_[nxt] == 1) return true;    // 撞回路径上的节点，成环
            if (state_[nxt] == 0 && hasCycle(nxt)) return true;
        }
        state_[course] = 2;                       // 整棵子树验证完毕，标黑
        return false;
    }
};
