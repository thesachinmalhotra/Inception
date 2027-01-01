class Twitter {
    unordered_map<int, vector<pair<int, int>>> tweets;
    unordered_map<int, unordered_set<int>> following;
    int timestamp = 0;

   public:
    Twitter() {}

    void postTweet(int userId, int tweetId) { tweets[userId].push_back({timestamp++, tweetId}); }

    vector<int> getNewsFeed(int userId) {
        priority_queue<tuple<int, int, int>> pq;

        auto addLatest = [&](int id) {
            if (!tweets[id].empty()) {
                int i = tweets[id].size() - 1;
                pq.push({tweets[id][i].first, id, i});
            }
        };

        addLatest(userId);

        for (int id : following[userId]) {
            addLatest(id);
        }

        vector<int> feed;

        while (!pq.empty() && feed.size() < 10) {
            auto [time, id, i] = pq.top();
            pq.pop();

            feed.push_back(tweets[id][i].second);

            if (i > 0) {
                pq.push({tweets[id][i - 1].first, id, i - 1});
            }
        }

        return feed;
    }

    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) following[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) { following[followerId].erase(followeeId); }
};