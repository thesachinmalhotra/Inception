class Solution {
   public:
    bool isPalindrome(const string& s, int left, int right) {
        while (left < right) {
            if (s[left] != s[right]) return false;

            left++;
            right--;
        }
        return true;
    }

    vector<vector<string>> partition(string s) {
        vector<vector<string>> result;
        vector<string> current;

        function<void(int)> backtrack = [&](int start) {
            if (start == s.size()) {
                result.push_back(current);
                return;
            }

            for (int end = start; end < s.size(); end++) {
                if (!isPalindrome(s, start, end)) continue;
                
                    current.push_back(s.substr(start, end - start + 1));

                backtrack(end + 1);

                current.pop_back();
            }
        };

        backtrack(0);
        return result;
    }
};
