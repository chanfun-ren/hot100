# -*- coding: utf-8 -*-
"""生成的 HTML 与 site.js 约定钩子的结构自检。"""
import glob
import os
import sys

os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

PICKS = {
    "index.html": ["data-prog", "data-prog-bar", "data-prog-stat", "data-prog-sub",
                   "data-prog-diff", 'id="prog-map"', "data-sync", "data-sync-token",
                   "data-sync-connect"],
    "problems.html": ["data-prog", "data-prog-bar", "data-prog-stat", "data-prog-diff",
                      'id="prog-map"', 'id="rows"', 'id="q"', 'id="f-diff"',
                      'id="f-topic"', 'id="f-state"', 'id="count"',
                      "data-toggle-done", 'class="dot"', "data-sync"],
    "problems/two-sum.html": ["data-toggle-done", "data-on=", "data-off=",
                              "https://leetcode.cn/problems/two-sum/"],
    "topics/hash.html": ["data-prog-topic", "data-pid="],
    "daily.html": ["data-pid="],
}

ok = True
for name, needles in PICKS.items():
    if not os.path.isfile(name):
        print("MISSING FILE", name)
        ok = False
        continue
    body = open(name, encoding="utf-8").read()
    for n in needles:
        if n not in body:
            ok = False
            print("MISS", name, "->", n)

sample = ["index.html", "problems.html", "daily.html"] + sorted(glob.glob("problems/*.html"))[:5] \
    + sorted(glob.glob("topics/*.html"))[:3]
bad = [f for f in sample if "assets/site.js?v=3" not in open(f, encoding="utf-8").read()]
print("asset version missing:", bad or "none")

# 每个题目页都必须有非空的 LeetCode 外链
empty = []
for f in glob.glob("problems/*.html"):
    body = open(f, encoding="utf-8").read()
    if "在 LeetCode 打开" not in body:
        continue
    if 'href=""' in body:
        empty.append(f)
print("empty leetcode href:", empty or "none")

print("structure check:", "PASS" if ok and not bad and not empty else "FAIL")
sys.exit(0 if ok and not bad and not empty else 1)
