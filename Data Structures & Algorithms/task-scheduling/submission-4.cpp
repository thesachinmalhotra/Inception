class Solution {
   public:
    int leastInterval(vector<char>& tasks, int n) {
        array<int, 26> freq{};
        for (char task : tasks) {
            ++freq[task - 'A'];
        }

        priority_queue<int> pq;
        for (int count : freq) {
            if (count > 0) pq.push(count);
        }

        int intervals = 0;
        while (!pq.empty()) {
            int cycle = n + 1;
            vector<int> remaining;
            remaining.reserve(cycle);

            int executed = 0;
            while (cycle > 0 && !pq.empty()) {
                int count = pq.top();
                pq.pop();
                if (--count > 0) {
                    remaining.push_back(count);
                }
                ++executed;
                --cycle;
            }

            for (int count : remaining) {
                pq.push(count);
            }

            // Full cycle if more tasks remain; otherwise only the tasks actually run.
            intervals += pq.empty() ? executed : (n + 1);
        }

        return intervals;
    }
};