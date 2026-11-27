// 解法二：省掉 visited 数组，把走过的格子改成占位符当标记，额外空间只剩递归深度
class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        int rows = (int)board.size();
        int cols = (int)board[0].size();
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (search(board, word, r, c, 0)) return true;
        return false;
    }

private:
    bool search(vector<vector<char>>& board, const string& word, int r, int c, int k) {
        if (k == (int)word.size()) return true;   // 整根 word 都对上了
        int rows = (int)board.size();
        int cols = (int)board[0].size();
        if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
        if (board[r][c] != word[k]) return false;
        char ch = board[r][c];
        board[r][c] = '#';   // 本路径占用该格，棋盘只有字母，'#' 不可能撞上
        bool found = search(board, word, r + 1, c, k + 1) || search(board, word, r - 1, c, k + 1)
                  || search(board, word, r, c + 1, k + 1) || search(board, word, r, c - 1, k + 1);
        board[r][c] = ch;    // 回溯：把格子还原给别的分支用
        return found;
    }
};
