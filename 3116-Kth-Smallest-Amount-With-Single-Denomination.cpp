class Solution {
public:
    long long gcd(long long a, long long b) {
        while (b) {
            long long temp = a % b;
            a = b;
            b = temp;
        }
        return a;
    }

    long long lcm(long long a, long long b) {
        return a / gcd(a, b) * b;
    }

    long long count(long long x, vector<int>& coins) {
        long long total = 0;
        int n = coins.size();

        for (int mask = 1; mask < (1 << n); mask++) {
            long long multiple = 1;
            int bits = 0;
            bool tooLarge = false;

            for (int i = 0; i < n; i++) {
                if (mask & (1 << i)) {
                    bits++;
                    multiple = lcm(multiple, coins[i]);

                    if (multiple > x) {
                        tooLarge = true;
                        break;
                    }
                }
            }

            if (tooLarge)
                continue;

            if (bits % 2 == 1)
                total += x / multiple;
            else
                total -= x / multiple;
        }

        return total;
    }

    long long findKthSmallest(vector<int>& coins, int k) {
        long long left = 1;
        long long right = 1LL * coins[0] * k;

        for (int coin : coins) {
            right = min(right, 1LL * coin * k);
        }

        while (left < right) {
            long long mid = left + (right - left) / 2;

            if (count(mid, coins) >= k)
                right = mid;
            else
                left = mid + 1;
        }

        return left;
    }
};
