#include <stdio.h>

#define MAX 1000
#define INF 1000000

int coins[] = {1, 2, 5, 10, 20, 50, 100};
int n = 7;

void greedy(int amount) {
    int result[MAX];
    int k = 0;

    for (int i = n - 1; i >= 0; i--) {
        while (amount >= coins[i]) {
            amount -= coins[i];
            result[k++] = coins[i];
        }
    }

    printf("\nGreedy coins: ");
    for (int i = 0; i < k; i++)
        printf("%d ", result[i]);

    printf("\nTotal coins (Greedy): %d\n", k);
}

int dpSolve(int amount) {
    int dp[MAX];

    for (int i = 0; i <= amount; i++)
        dp[i] = INF;

    dp[0] = 0;

    for (int i = 1; i <= amount; i++) {
        for (int j = 0; j < n; j++) {
            if (i >= coins[j]) {
                if (dp[i] > dp[i - coins[j]] + 1)
                    dp[i] = dp[i - coins[j]] + 1;
            }
        }
    }

    return dp[amount];
}

int main() {
    int amount;

    printf("Enter amount: ");
    scanf("%d", &amount);

    greedy(amount);
    int dpAns = dpSolve(amount);

    printf("\nMinimum coins (DP): %d\n", dpAns);

    return 0;
}