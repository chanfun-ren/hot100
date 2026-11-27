#!/usr/bin/env bash
# 在 WSL / Linux 里对全部 C++ 解法做编译校验（只需要 g++）。
#
# 用法：
#   bash /mnt/c/Users/chanfun/Documents/deepseek-harness/default-workspace/hot100/tools/compile_check.sh
#
# 产物：仓库根目录下的 compile_report.txt
#   全部通过 -> 只有一行 total=N fail=0
#   有失败   -> 每个失败文件一段 ### FAIL <文件名> + 前 20 行编译器错误
set -u

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="$ROOT/compile_report.txt"

if ! command -v g++ >/dev/null 2>&1; then
  echo "找不到 g++。先装：sudo apt-get install -y g++" >&2
  exit 2
fi

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

PRELUDE="$TMP/prelude.h"
cat > "$PRELUDE" <<'EOF'
// LeetCode 平台隐式提供的头文件与结构体（编译校验用）
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Node {
public:
    int val;
    Node *next;
    Node *random;
    Node *left;
    Node *right;
    Node() : val(0), next(nullptr), random(nullptr), left(nullptr), right(nullptr) {}
    Node(int _val) : val(_val), next(nullptr), random(nullptr), left(nullptr), right(nullptr) {}
    Node(int _val, Node *_next, Node *_random)
        : val(_val), next(_next), random(_random), left(nullptr), right(nullptr) {}
};
EOF

: > "$OUT"
total=0
fail=0

for f in "$ROOT"/data/code/*.cpp; do
  [ -e "$f" ] || continue
  total=$((total + 1))
  tu="$TMP/tu.cpp"
  printf '#include "%s"\n#include "%s"\n' "$PRELUDE" "$f" > "$tu"
  if ! err="$(g++ -std=c++17 -fsyntax-only -w "$tu" 2>&1)"; then
    fail=$((fail + 1))
    {
      echo "### FAIL $(basename "$f")"
      echo "$err" | head -20
      echo
    } >> "$OUT"
  fi
done

echo "total=$total fail=$fail" >> "$OUT"

echo "=========================================="
echo "C++ 编译校验：$total 个文件，失败 $fail 个"
echo "报告已写入：$OUT"
if [ "$fail" -gt 0 ]; then
  echo "失败示例："
  grep -m 3 '^### FAIL' "$OUT"
fi
echo "=========================================="
[ "$fail" -eq 0 ]
