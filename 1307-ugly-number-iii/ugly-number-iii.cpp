#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        
        auto lcm = [](long long x, long long y) {
            return (x / std::gcd(x, y)) * y;
        };

        long long ab = lcm(A, B);
        long long bc = lcm(B, C);
        long long ac = lcm(A, C);
        long long abc = lcm(ab, C);

        auto count = [&](long long x) {
            return (x / A) + (x / B) + (x / C) 
                 - (x / ab) - (x / bc) - (x / ac) 
                 + (x / abc);
        };

        long long left = 1, right = 2e9;
        while (left < right) {
            long long mid = left + (right - left) / 2;
            if (count(mid) >= n) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return static_cast<int>(left);
    }
};