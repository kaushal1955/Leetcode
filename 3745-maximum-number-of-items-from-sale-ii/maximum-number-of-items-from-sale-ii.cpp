class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int min_price = INT_MAX;
        int max_factor = 0;
        for (const auto& item : items) {
            min_price = min(min_price, item[1]);
            max_factor = max(max_factor, item[0]);
        }

        // Count frequency of each factor
        vector<int> freq(max_factor + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }

        // Compute number of items whose factor is divisible by f
        vector<int> div_count(max_factor + 1, 0);
        for (int f = 1; f <= max_factor; ++f) {
            if (freq[f] == 0) continue;
            for (int multiple = f; multiple <= max_factor; multiple += f) {
                div_count[f] += freq[multiple];
            }
        }

        // Group profitable value-2 copies by price
        map<long long, long long> value2_offers;
        for (const auto& item : items) {
            int f = item[0];
            long long price = item[1];
            long long gain = div_count[f] - 1;
            if (gain > 0 && price < 2LL * min_price) {
                value2_offers[price] += gain;
            }
        }

        long long total_items = 0;
        long long rem_budget = budget;

        // Greedily purchase cheapest value-2 units
        for (auto& [price, count] : value2_offers) {
            long long buy = min(count, rem_budget / price);
            total_items += 2 * buy;
            rem_budget -= buy * price;
            if (rem_budget < price) break;
        }

        // Spend remaining budget on the cheapest item (value-1 units)
        total_items += rem_budget / min_price;

        return static_cast<int>(total_items);
    }
};