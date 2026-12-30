class Solution {
public:
    vector<string> maxNumOfSubstrings(string s) {
        int n = s.size();

        vector<int> first(26, n), last(26, -1);

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            first[c] = min(first[c], i);
            last[c] = i;
        }

        vector<pair<int, int>> intervals;

        for (int i = 0; i < 26; i++) {
            if (last[i] == -1) continue;

            int l = first[i];
            int r = last[i];
            bool valid = true;

            for (int j = l; j <= r; j++) {
                int c = s[j] - 'a';

                if (first[c] < l) {
                    valid = false;
                    break;
                }

                r = max(r, last[c]);
            }

            if (valid) {
                intervals.push_back({l, r});
            }
        }

        sort(intervals.begin(), intervals.end(),
             [](pair<int, int>& a, pair<int, int>& b) {
                 return a.second < b.second;
             });

        vector<string> ans;
        int end = -1;

        for (auto p : intervals) {
            if (p.first > end) {
                ans.push_back(s.substr(p.first, p.second - p.first + 1));
                end = p.second;
            }
        }

        return ans;
    }
};
