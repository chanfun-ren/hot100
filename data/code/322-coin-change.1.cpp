// 解法一：BFS 分层搜索，时间 O(amount·k)，空间 O(amount)
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        if (amount == 0) return 0;                  // 不取任何硬币就是唯一答案
        vector<char> visited(amount + 1, 0);
        queue<int> q;
        q.push(amount);
        visited[amount] = 1;
        int used = 0;                               // 已用硬币数 = 当前层号
        while (!q.empty()) {
            ++used;
            for (int left = (int)q.size(); left > 0; --left) {   // 逐层展开
                int rest = q.front();
                q.pop();
                for (int c : coins) {
                    int nxt = rest - c;
                    if (nxt < 0) continue;          // 面额无序，不能用 break
                    if (nxt == 0) return used;      // 第一次减到 0，枚数最少
                    if (!visited[nxt]) {
                        visited[nxt] = 1;
                        q.push(nxt);
                    }
                }
            }
        }
        return -1;                                  // 所有可达金额都试过了
    }
};
