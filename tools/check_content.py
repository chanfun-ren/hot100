#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""内容文件校验器。

用法:
    python tools/check_content.py data/problems/1.json
    python tools/check_content.py data/puzzles/eight-batteries.json
    python tools/check_content.py --all

校验 rules:
  problem: 文本字段必须是非空字符串数组（每个元素单行、不含换行符），
           approaches >= 2，每个 approach 必须有对应的 C++ 代码文件
           data/code/<id>-<slug>.<n>.cpp，代码需含 class Solution 且花括号配平。
  puzzle:  question/analysis/answer/key_points 为非空单行字符串数组。
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BAD = ["TODO", "todo", "待补充", "此处省略", "代码略", "略去", "XXXX", "......", "（略）"]
DIFF = {"easy", "medium", "hard"}


def fail(path, msg):
    print("FAIL  %s\n      %s" % (path, msg))
    return 1


def load(path):
    with open(path, "r", encoding="utf-8-sig") as f:
        return json.load(f)


def text_list(path, key, val, min_len, min_items=1, max_items=99):
    errs = []
    if not isinstance(val, list):
        return ["%s 必须是字符串数组" % key]
    if not (min_items <= len(val) <= max_items):
        errs.append("%s 需要 %d-%d 段，当前 %d" % (key, min_items, max_items, len(val)))
    for i, s in enumerate(val):
        if not isinstance(s, str):
            errs.append("%s[%d] 不是字符串" % (key, i))
            continue
        if "\n" in s or "\r" in s:
            errs.append("%s[%d] 含真实换行，请拆成数组元素" % (key, i))
        if len(s.strip()) < min_len:
            errs.append("%s[%d] 太短（%d 字，至少 %d）" % (key, i, len(s.strip()), min_len))
    return errs


def check_code(path, cpp_rel, idx, class_name="Solution"):
    cpp = os.path.join(ROOT, cpp_rel.replace("/", os.sep))
    if not os.path.isfile(cpp):
        return ["approach %d 缺代码文件 %s" % (idx, cpp_rel)]
    errs = []
    with open(cpp, "r", encoding="utf-8-sig") as f:
        src = f.read()
    # 设计题（Trie / LRUCache / MinStack / MedianFinder）的类名不是 Solution，
    # 由题解 JSON 的 class_name 字段指定。
    pat = re.compile(r"^\s*class\s+" + re.escape(class_name) + r"\b", re.M)
    if not pat.search(src):
        errs.append("%s 中找不到 class %s" % (cpp_rel, class_name))
    if src.count("{") != src.count("}"):
        errs.append("%s 花括号不配平（{ %d 个，} %d 个），可能被截断"
                    % (cpp_rel, src.count("{"), src.count("}")))
    if len(src.strip()) < 120:
        errs.append("%s 代码过短（%d 字符）" % (cpp_rel, len(src.strip())))
    for b in BAD:
        if b in src:
            errs.append("%s 含占位符 %r" % (cpp_rel, b))
    # 只拦截「整行都是省略号」的截断代码；正文里 "0,1,...,n-1" 这种正常写法放行
    for ln in src.splitlines():
        if re.fullmatch(r"[/*\s]*\.{2,}[/*\s]*", ln.strip()):
            errs.append("%s 有整行省略号，禁止省略代码" % cpp_rel)
            break
    if "…" in src:
        errs.append("%s 含中文省略号 …，禁止省略代码" % cpp_rel)
    return errs


def check_problem(path):
    d = load(path)
    errs = []
    for k in ("id", "slug", "difficulty", "tags", "brief", "insight", "approaches",
              "best", "pitfalls", "followups"):
        if k not in d:
            errs.append("缺少字段 %s" % k)
    if errs:
        return [fail(path, e) for e in errs] and sum(errs)

    if not isinstance(d["id"], int):
        errs.append("id 必须是整数")
    if d["difficulty"] not in DIFF:
        errs.append("difficulty 必须是 easy/medium/hard")
    if not re.fullmatch(r"[a-z0-9]+(-[a-z0-9]+)*", str(d["slug"])):
        errs.append("slug 只能小写字母数字和连字符")
    errs += text_list(path, "tags", d["tags"], 1, 2, 5)
    errs += text_list(path, "brief", [d["brief"]] if isinstance(d["brief"], str) else d["brief"], 15, 1, 1)
    errs += text_list(path, "insight", d["insight"], 30, 1, 4)
    errs += text_list(path, "pitfalls", d["pitfalls"], 8, 2, 6)
    errs += text_list(path, "followups", d["followups"], 10, 1, 4)
    if not isinstance(d["best"], str) or len(d["best"].strip()) < 15:
        errs.append("best 太短")

    aps = d.get("approaches") or []
    if not isinstance(aps, list) or len(aps) < 2:
        errs.append("approaches 至少 2 个解法")
    class_name = d.get("class_name") or "Solution"
    if not re.fullmatch(r"[A-Za-z_]\w*", str(class_name)):
        errs.append("class_name 不合法")
    for i, a in enumerate(aps, 1):
        if not isinstance(a, dict):
            errs.append("approaches[%d] 不是对象" % i)
            continue
        for k in ("name", "idea", "complexity"):
            if not isinstance(a.get(k), str) or not a[k].strip():
                errs.append("approaches[%d].%s 缺失" % (i, k))
        if isinstance(a.get("idea"), str) and len(a["idea"].strip()) < 40:
            errs.append("approaches[%d].idea 太短" % i)
        if isinstance(a.get("complexity"), str) and "O(" not in a["complexity"]:
            errs.append("approaches[%d].complexity 需写明大 O" % i)
        errs += check_code(path, "data/code/%d-%s.%d.cpp" % (d["id"], d["slug"], i), i, class_name)

    for b in BAD:
        if b in json.dumps(d, ensure_ascii=False):
            errs.append("内容含占位符 %r" % b)

    return report(path, errs)


def check_puzzle(path):
    d = load(path)
    errs = []
    for k in ("slug", "title", "category", "difficulty", "question", "analysis",
              "answer", "key_points"):
        if k not in d:
            errs.append("缺少字段 %s" % k)
    if errs:
        return report(path, errs)
    if d["difficulty"] not in DIFF:
        errs.append("difficulty 必须是 easy/medium/hard")
    errs += text_list(path, "question", d["question"], 20, 1, 4)
    errs += text_list(path, "analysis", d["analysis"], 40, 1, 6)
    errs += text_list(path, "answer", d["answer"], 20, 1, 4)
    errs += text_list(path, "key_points", d["key_points"], 8, 2, 6)
    if "variants" in d:
        errs += text_list(path, "variants", d["variants"], 8, 1, 5)
    return report(path, errs)


def report(path, errs):
    if not errs:
        print("OK    %s" % path)
        return 0
    for e in errs:
        fail(path, e)
    return 1


def main(argv):
    if "--all" in argv:
        total = bad = 0
        for sub, fn in (("data/problems", check_problem), ("data/puzzles", check_puzzle)):
            d = os.path.join(ROOT, sub)
            if not os.path.isdir(d):
                continue
            for name in sorted(os.listdir(d)):
                if not name.endswith(".json"):
                    continue
                total += 1
                bad += 1 if fn(os.path.join(d, name)) else 0
        print("\n%d 个文件，%d 个失败" % (total, bad))
        return 1 if bad else 0
    if not argv:
        print(__doc__)
        return 2
    rc = 0
    for p in argv:
        if not os.path.isfile(p):
            print("FAIL  文件不存在 %s" % p)
            rc = 1
            continue
        rc |= check_puzzle(p) if os.path.basename(os.path.dirname(p)).startswith("puzzle") else check_problem(p)
    return rc


if __name__ == "__main__":
    sys.exit(main([a for a in sys.argv[1:]]))
