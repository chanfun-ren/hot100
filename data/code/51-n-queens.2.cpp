// 解法二：逐行回溯，用三条占用标记把「这个位置能不能放」压到 O(1)
class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        size = n;
        col.assign(n, false);
        diag.assign(2 * n, false);   // 主对角线，编号 row - col + n - 1
        anti.assign(2 * n, false);   // 副对角线，编号 row + col
        board.assign(n, string(n, '.'));
        result.clear();
        solve(0);
        return result;
    }

private:
    int size;
    vector<bool> col;
    vector<bool> diag;
    vector<bool> anti;
    vector<string> board;
    vector<vector<string>> result;

    void solve(int row) {
        if (row == size) {
            result.push_back(board);
            return;
        }
        for (int c = 0; c < size; ++c) {
            int d = row - c + size - 1;
            int a = row + c;
            if (col[c] || diag[d] || anti[a]) continue;   // 同列或同斜线已有皇后
            col[c] = diag[d] = anti[a] = true;
            board[row][c] = 'Q';
            solve(row + 1);
            board[row][c] = '.';
            col[c] = diag[d] = anti[a] = false;
        }
    }
};
