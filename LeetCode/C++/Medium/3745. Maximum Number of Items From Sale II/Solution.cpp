class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);
        long long min_price = LLONG_MAX;

        for (const auto& item : items) {
            freq[item[0]]++;
            min_price = min(min_price, (long long)item[1]);
        }

        // Precompute number of items whose factor is divisible by f
        vector<int> divisible_count(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int m = f; m <= n; m += f) {
                divisible_count[f] += freq[m];
            }
        }

        // Keep only items whose value-2 price is strictly better than 2 * min_price
        vector<pair<long long, long long>> candidates;
        for (const auto& item : items) {
            long long price = item[1];
            long long gain = divisible_count[item[0]] - 1;
            if (gain > 0 && price < 2 * min_price) {
                candidates.push_back({price, gain});
            }
        }

        sort(candidates.begin(), candidates.end());

        long long rem_budget = budget;
        long long total_items = 0;
        long long best_ans = rem_budget / min_price; // Baseline: buy only min_price

        for (const auto& [price, gain] : candidates) {
            if (rem_budget < price) break;

            long long can_buy = min(gain, rem_budget / price);
            total_items += can_buy * 2;
            rem_budget -= can_buy * price;

            // Check total if we fill remaining budget with min_price
            best_ans = max(best_ans, total_items + rem_budget / min_price);

            // Edge case: buying 1 fewer copy of this item might unlock 2+ copies of min_price
            if (can_buy > 0) {
                long long alt_items = (total_items - 2) + (rem_budget + price) / min_price;
                best_ans = max(best_ans, alt_items);
            }
        }

        return best_ans;
    }
};