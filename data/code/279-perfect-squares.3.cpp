// 解法三：数论判定，时间 O(√n)，空间 O(1)
class Solution {
public:
    int numSquares(int n) {
        if (isSquare(n)) return 1;              // 本身就是完全平方数
        while (n % 4 == 0) n /= 4;              // 除掉 4^a 不影响答案，却能让 8b + 7 显形
        if (n % 8 == 7) return 4;               // 勒让德三平方定理：4^a(8b + 7) 必须用四个
        // 剩下只需区分「两个」和「三个」：能拆成 a² + b² 就是两个
        for (int a = 1; a * a < n; ++a) {
            if (isSquare(n - a * a)) return 2;
        }
        return 3;
    }
private:
    bool isSquare(int x) {
        int r = (int)std::sqrt((double)x);
        // sqrt 的浮点误差最多让取整差 1，把 r - 1、r、r + 1 都试一遍就能兜住
        for (int cand = max(r - 1, 0); cand <= r + 1; ++cand) {
            if ((long long)cand * cand == x) return true;
        }
        return false;
    }
};
