// 解法一：逐行放皇后，放入前扫一遍已放好的皇后逐个判冲突
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> res;
        vector<string> board(n, string(n, '.'));
        vector<int> queenCol;   // 第 r 行的皇后放在 queenCol[r] 列
        place(0, board, queenCol, res);
        return res;
    }

private:
    void place(int row, vector<string>& board, vector<int>& queenCol,
               vector<vector<string>>& res) {
        int n = (int)board.size();
        if (row == n) {   // 每一行都放好了
            res.push_back(board);
            return;
        }
        for (int c = 0; c < n; ++c) {
            bool safe = true;
            for (int r = 0; r < row && safe; ++r) {
                // 同列，或同一斜线（行距等于列距）
                if (queenCol[r] == c || abs(queenCol[r] - c) == row - r) safe = false;
            }
            if (!safe) continue;
            queenCol.push_back(c);
            board[row][c] = 'Q';
            place(row + 1, board, queenCol, res);
            board[row][c] = '.';
            queenCol.pop_back();
        }
    }
};
