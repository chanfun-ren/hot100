#!/usr/bin/env bash
# 在 WSL / Linux 里对全部 C++ 解法做编译校验（只需要 g++）。
#
# 用法：
#   bash /mnt/c/Users/chanfun/Documents/deepseek-harness/default-workspace/hot100/tools/compile_check.sh
#
# 产物：仓库根目录 compile_report.txt
#   全部通过 -> 只有一行 total=N fail=0
#   有失败   -> 每个失败文件一段 "### FAIL <文件名>" + 前 20 行编译器输出
#
# 可靠性设计（重要）：
#   并行编译时，每个文件必须写出一个状态标记（PASS/FAIL）。最后核对
#   PASS+FAIL 是否等于文件总数——不相等说明有 worker 没跑完，直接报内部错误并
#   返回码 3，避免把“漏报”当成“全部通过”。
#
# 性能：预编译头（PCH）避免每个文件重解析整个标准库；16 路并行，270 个文件约 15 秒。
set -u

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="$ROOT/compile_report.txt"
JOBS="${JOBS:-$(nproc 2>/dev/null || echo 4)}"

if ! command -v g++ >/dev/null 2>&1; then
  echo "找不到 g++。先装：sudo apt-get install -y g++" >&2
  exit 2
fi

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
mkdir -p "$TMP/mark"

PRELUDE="$TMP/prelude.h"
cat > "$PRELUDE" <<'EOF'
// LeetCode 平台隐式提供的头文件与结构体（仅用于编译校验）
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

if ! g++ -std=c++17 -x c++-header "$PRELUDE" -o "$PRELUDE.gch" 2>"$TMP/pch.err"; then
  echo "预编译头失败：" >&2
  head -10 "$TMP/pch.err" >&2
  exit 2
fi

export TMP PRELUDE
check_one() {
  local f="$1" base tu out rc
  base="${f##*/}"
  tu="$TMP/tu.$$.${RANDOM}.cpp"
  printf '#include "%s"\n#include "%s"\n' "$PRELUDE" "$f" > "$tu"
  if out="$(g++ -std=c++17 -fsyntax-only -w "$tu" 2>&1)"; then
    printf 'PASS' > "$TMP/mark/$base.pass"
  else
    printf 'FAIL' > "$TMP/mark/$base.fail"
    printf '%s\n' "$out" | head -20 > "$TMP/mark/$base.err"
  fi
  rm -f "$tu"
  return 0
}
export -f check_one

mapfile -d '' FILES < <(find "$ROOT/data/code" -maxdepth 1 -name '*.cpp' -print0 | sort -z)
TOTAL="${#FILES[@]}"

START=$(date +%s)
printf '%s\0' "${FILES[@]}" | xargs -0 -n1 -P "$JOBS" bash -c 'check_one "$1"' _
ELAPSED=$(( $(date +%s) - START ))

PASS=$(find "$TMP/mark" -name '*.pass' | wc -l | tr -d ' ')
FAIL=$(find "$TMP/mark" -name '*.fail' | wc -l | tr -d ' ')

: > "$OUT"
if [ "$FAIL" -gt 0 ]; then
  while IFS= read -r e; do
    b="$(basename "$e" .err)"
    {
      echo "### FAIL $b"
      cat "$e"
      echo
    } >> "$OUT"
  done < <(find "$TMP/mark" -name '*.err' | sort)
fi
echo "total=$TOTAL fail=$FAIL" >> "$OUT"

echo "=========================================="
echo "C++ 编译校验：$TOTAL 个文件，通过 $PASS，失败 $FAIL，用时 ${ELAPSED}s（jobs=$JOBS）"
echo "报告：$OUT"
if [ "$FAIL" -gt 0 ]; then
  echo "失败文件："
  grep -h '^### FAIL' "$OUT" | head -10
fi
echo "=========================================="

if [ $((PASS + FAIL)) -ne "$TOTAL" ]; then
  echo "内部错误：状态标记数 $((PASS + FAIL)) != 文件总数 $TOTAL，结果不可信。" >&2
  exit 3
fi

[ "$FAIL" -eq 0 ]
