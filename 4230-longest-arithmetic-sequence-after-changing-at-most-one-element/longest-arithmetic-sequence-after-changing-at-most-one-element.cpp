class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<int> left(n, 2);
        left[0] = 1;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        vector<int> right(n, 2);
        right[n - 1] = 1;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; ++i) {
            ans = max(ans, left[i]);
        }

        for (int i = 0; i < n; ++i) {
            if (i >= 1) {
                ans = max(ans, left[i - 1] + 1);
            }
            if (i <= n - 2) {
                ans = max(ans, right[i + 1] + 1);
            }
            if (i > 0 && i < n - 1) {
                long long diffSum = (long long)nums[i + 1] - nums[i - 1];
                if (diffSum % 2 == 0) {
                    long long d = diffSum / 2;
                    int len = 3;
                    if (i - 2 >= 0 && (long long)nums[i - 1] - nums[i - 2] == d) {
                        len = left[i - 1] + 2;
                    }
                    if (i + 2 < n && (long long)nums[i + 2] - nums[i + 1] == d) {
                        if (i - 2 >= 0 && (long long)nums[i - 1] - nums[i - 2] == d) {
                            len = left[i - 1] + 1 + right[i + 1];
                        } else {
                            len = 2 + right[i + 1];
                        }
                    }
                    ans = max(ans, len);
                }
            }
        }

        return ans;
    }
};