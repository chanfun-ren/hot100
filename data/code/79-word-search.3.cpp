// 解法三：先做字符频次预检，再从 word 两端里在棋盘上更稀有的一端开始搜
class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        int rows = (int)board.size();
        int cols = (int)board[0].size();
        int need[256] = {0};
        int have[256] = {0};
        for (char ch : word) ++need[(unsigned char)ch];
        for (const auto& row : board)
            for (char ch : row) ++have[(unsigned char)ch];
        for (char ch : word)
            if (need[(unsigned char)ch] > have[(unsigned char)ch]) return false;  // 字都不够，必无解
        // 路径是无向的，反过来搜等价；从稀有端出发能让搜索树小一个量级
        if (have[(unsigned char)word.back()] < have[(unsigned char)word.front()])
            reverse(word.begin(), word.end());
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (search(board, word, r, c, 0)) return true;
        return false;
    }

private:
    bool search(vector<vector<char>>& board, const string& word, int r, int c, int k) {
        if (k == (int)word.size()) return true;
        int rows = (int)board.size();
        int cols = (int)board[0].size();
        if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
        if (board[r][c] != word[k]) return false;
        char ch = board[r][c];
        board[r][c] = '#';
        bool found = search(board, word, r + 1, c, k + 1) || search(board, word, r - 1, c, k + 1)
                  || search(board, word, r, c + 1, k + 1) || search(board, word, r, c - 1, k + 1);
        board[r][c] = ch;
        return found;
    }
};
