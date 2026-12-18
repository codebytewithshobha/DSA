class Solution {
public:
    int solve(vector<int>& coins, int i, int amount,
              vector<vector<int>>& dp) {

        // Base cases
        if(amount == 0) return 0;

        if(i == coins.size()) return INT_MAX;

        if(dp[i][amount] != -1)
            return dp[i][amount];

        int take = INT_MAX;
        int notake = INT_MAX;

        // Take: same coin can be used again
        if(coins[i] <= amount) {
            int res = solve(coins, i, amount - coins[i], dp);

            if(res != INT_MAX)
                take = 1 + res;
        }

        // Not take: move to next coin
        notake = solve(coins, i + 1, amount, dp);

        return dp[i][amount] = min(take, notake);
    }

    int coinChange(vector<int>& coins, int amount) {

        int n = coins.size();

        vector<vector<int>> dp(n, vector<int>(amount + 1, -1));

        int ans = solve(coins, 0, amount, dp);

        return ans == INT_MAX ? -1 : ans;
    }
};