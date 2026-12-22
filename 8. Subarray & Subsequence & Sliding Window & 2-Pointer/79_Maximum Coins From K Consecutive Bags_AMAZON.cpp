/* 
Q. Maximum Coins From K Consecutive Bags - AMZON 2026 

There are an infinite amount of bags on a number line, one bag for each coordinate. Some of these bags contain coins.
You are given a 2D array coins, where coins[i] = [li, ri, ci] denotes that every bag from li to ri contains ci coins.
The segments that coins contain are non-overlapping.
You are also given an integer k.
Return the maximum amount of coins you can obtain by collecting k consecutive bags.

Input: coins = [[8,10,1],[1,3,2],[5,6,4]], k = 4
Output: 10
Explanation: Selecting bags at positions [3, 4, 5, 6] gives the maximum number of coins: 2 + 0 + 4 + 4 = 10.


Input: coins = [[1,10,3]], k = 2
Output: 6
Explanation: Selecting bags at positions [1, 2] gives the maximum number of coins: 3 + 3 = 6.

*/

class Solution {
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        sort(coins.begin(), coins.end());

        int n = coins.size();
        long long ans = 0;
        long long sum = 0;

        // Pass 1: Window ends at a segment's right endpoint.
        int j = 0;

        for (int i = 0; i < n; i++) {

            long long l = coins[i][0];
            long long r = coins[i][1];
            long long c = coins[i][2];

            sum += (r - l + 1) * c;

            // - while: Removes segments that are completely outside the window.
            // - extra: Removes the portion of the first remaining segment that is partially outside the window.

            while (coins[j][1] < r - k + 1) {
                sum -= 1LL * (coins[j][1] - coins[j][0] + 1)
                       * coins[j][2];
                j++;
            }

            // Remove the portion outside the window.
            long long extra = max(0LL, r - k + 1 - coins[j][0]);

            ans = max(ans, sum - extra * coins[j][2]);
        }

        // Pass 2: Reverse segments.
        reverse(coins.begin(), coins.end());

        sum = 0;
        j = 0;

        for (int i = 0; i < n; i++) {

            long long l = coins[i][0];
            long long r = coins[i][1];
            long long c = coins[i][2];

            sum += (r - l + 1) * c;

            while (coins[j][0] > l + k - 1) {
                sum -= 1LL * (coins[j][1] - coins[j][0] + 1)
                       * coins[j][2];
                j++;
            }

            // Remove the portion outside the window.
            long long extra = max(0LL, coins[j][1] - (l + k - 1));

            ans = max(ans, sum - extra * coins[j][2]);
        }

        return ans;
    }
};

// 0 1 2 3 4 5 6 7 8 9 10
// 0 2 2 2   4 4   1 1 1

// 1 3 2
// 5 6 4
// 8 10 1
