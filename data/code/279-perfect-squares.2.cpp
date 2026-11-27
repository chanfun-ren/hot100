// 解法二：BFS 分层求最少步数，时间 O(n√n)，空间 O(n)
class Solution {
public:
    int numSquares(int n) {
        vector<int> squares;                    // 升序，便于 nxt < 0 时提前收手
        for (int j = 1; j * j <= n; ++j) {
            squares.push_back(j * j);
        }
        vector<char> visited(n + 1, 0);
        queue<int> q;
        q.push(n);
        visited[n] = 1;
        int used = 0;                           // 已经用掉的平方数个数 = 当前层号
        while (!q.empty()) {
            ++used;
            for (int left = (int)q.size(); left > 0; --left) {   // 只展开当前这一层
                int cur = q.front();
                q.pop();
                for (int square : squares) {
                    int nxt = cur - square;
                    if (nxt < 0) break;         // 平方数升序，后面只会更小
                    if (nxt == 0) return used;  // 第一次减到 0，枚数必然最少
                    if (!visited[nxt]) {
                        visited[nxt] = 1;
                        q.push(nxt);
                    }
                }
            }
        }
        return 0;                               // n >= 1 时全用 1 一定能凑到，此处仅兜底
    }
};
