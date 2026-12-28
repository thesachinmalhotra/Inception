class Solution {
   public:
    int leastInterval(vector<char>& tasks, int n) {
        array<int, 26> freq{};
        int maxFreq = 0;

        for (char task : tasks) {
            maxFreq = max(maxFreq, ++freq[task - 'A']);
        }

        int maxCount = count(freq.begin(), freq.end(), maxFreq);
        int framedIntervals = (maxFreq - 1) * (n + 1) + maxCount;

        return max(static_cast<int>(tasks.size()), framedIntervals);
    }
};
