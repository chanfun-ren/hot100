// 解法三：把三条占用标记压进一个整数，用位运算枚举可用列
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        size = n;
        board.assign(n, string(n, '.'));
        result.clear();
        solve(0, 0, 0, 0);
        return result;
    }

private:
    int size;
    vector<string> board;
    vector<vector<string>> result;

    // cols / diag / anti 的二进制第 c 位为 1 表示该列（斜线）已被占用
    void solve(int row, int cols, int diag, int anti) {
        if (row == size) {
            result.push_back(board);
            return;
        }
        int full = (1 << size) - 1;
        int free = ~(cols | diag | anti) & full;   // 本行还能放的列
        while (free) {
            int bit = free & (-free);   // 取最低位的 1
            free ^= bit;
            int c = __builtin_ctz(bit); // 这个 1 在第几位，就是第几列
            board[row][c] = 'Q';
            // 往下一行时，主对角线的占用整体左移一位，副对角线右移一位
            solve(row + 1, cols | bit, ((diag | bit) << 1) & full, (anti | bit) >> 1);
            board[row][c] = '.';
        }
    }
};
