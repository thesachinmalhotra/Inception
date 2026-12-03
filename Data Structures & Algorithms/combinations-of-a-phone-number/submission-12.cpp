class Solution {
   public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        vector<string> result;
        string current;

        vector<string> mp = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

        function<void(int)> dfs = [&](int index) {
            if (index == digits.size()) {
                result.push_back(current);
                return;
            }

            int digit = digits[index] - '0';

            for (char c : mp[digit]) {
                current.push_back(c);
                dfs(index + 1);
                current.pop_back();
            }
        };
        
        dfs(0);
        return result;
    }
};
