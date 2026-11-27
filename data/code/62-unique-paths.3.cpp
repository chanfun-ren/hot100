// 解法三：组合数，时间 O(min(m, n))，空间 O(1)
class Solution {
public:
    int uniquePaths(int m, int n) {
        // 一共要走 m+n-2 步，其中 m-1 步向下，路线就是这 m-1 步的位置组合
        long long steps = m + n - 2;
        long long k = min(m - 1, n - 1);        // 取小的一侧，循环更短
        long long result = 1;
        for (long long i = 1; i <= k; ++i) {
            result = result * (steps - k + i) / i;   // 按 C(n, i) 递推，每一步都能整除
        }
        return (int)result;
    }
};
