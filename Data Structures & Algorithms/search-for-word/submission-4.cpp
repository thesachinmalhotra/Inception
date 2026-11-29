class Solution {
   public:
    bool exist(vector<vector<char>>& board, string word) {
        int rows = board.size();
        int cols = board[0].size();

        int dr[4] = {1, -1, 0, 0};
        int dc[4] = {0, 0, 1, -1};

        function<bool(int, int, int)> dfs = [&](int r, int c, int index) -> bool {
            if (index == word.size()) return true;

            if (r < 0 || c < 0 || r >= rows || c >= cols|| board[r][c] != word[index])
                return false;

            char temp = board[r][c];
            board[r][c] = '#';

            for (int d = 0; d < 4; d++) {
                if (dfs(r + dr[d], c + dc[d], index + 1)) {
                    board[r][c] = temp;
                    return true;
                }
            }

            board[r][c] = temp;
            return false;
        };

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                if (dfs(r, c, 0)) return true;
            }
        }
        return false;
    }
};
