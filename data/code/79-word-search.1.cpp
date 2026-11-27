// 解法一：每个格子当起点做 DFS，用 visited 数组标记当前路径上用过的格子
class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        rows = (int)board.size();
        cols = (int)board[0].size();
        visited.assign(rows, vector<bool>(cols, false));
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (dfs(board, word, r, c, 0)) return true;
        return false;
    }

private:
    int rows;
    int cols;
    vector<vector<bool>> visited;

    bool dfs(vector<vector<char>>& board, const string& word, int r, int c, int k) {
        if (k == (int)word.size()) return true;   // word 已全部匹配
        if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
        if (visited[r][c] || board[r][c] != word[k]) return false;
        visited[r][c] = true;
        bool found = dfs(board, word, r + 1, c, k + 1) || dfs(board, word, r - 1, c, k + 1)
                  || dfs(board, word, r, c + 1, k + 1) || dfs(board, word, r, c - 1, k + 1);
        visited[r][c] = false;                    // 换一条路径，这个格子要还回去
        return found;
    }
};
