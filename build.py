#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""LeetCode 热题 100 · 刷题手册 —— 静态站点生成器。

用法:
    python build.py                # 生成全部页面（含按日期推进的「每日一题」）
    python build.py --strict       # 有题解缺失时直接失败（CI 用）
    python build.py --date 2026-12-01   # 指定「今天」，用于预览未来某天
    python build.py --no-verify    # 跳过站内链接自检

设计要点:
  * 每日发布的题序由「专题轮转 + 难度递增」确定性地算出来，不依赖任何状态文件，
    因此 CI 每天跑一次即可，重复运行不会产生 diff。
  * 站点相对路径生成，可直接部署在 https://<user>.github.io/<repo>/ 子路径下。
"""
import argparse
import html
import json
import os
import re
import sys
from datetime import datetime, timedelta, timezone

ROOT = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.join(ROOT, "data")

DIFF_LABEL = {"easy": "简单", "medium": "中等", "hard": "困难"}
DIFF_RANK = {"easy": 0, "medium": 1, "hard": 2}
PUZZLE_CATS = ["称重与称量", "策略与信息", "概率与期望", "逻辑推理",
               "博弈与策略", "构造与数论", "递归与分治", "经典悖论"]

# 静态资源版本号：改了 assets/ 里的 js/css 就把它 +1，避免浏览器/Pages 缓存旧文件
ASSET_V = "3"

warnings = []


# ---------------------------------------------------------------- 基础工具
def load_json(path):
    with open(path, "r", encoding="utf-8-sig") as f:
        return json.load(f)


def esc(s):
    return html.escape(str(s), quote=True)


def paras(items):
    if isinstance(items, str):
        items = [items]
    return "".join("<p>%s</p>" % esc(x) for x in items)


def write_file(rel_path, content):
    full = os.path.join(ROOT, rel_path.replace("/", os.sep))
    os.makedirs(os.path.dirname(full) or ROOT, exist_ok=True)
    with open(full, "w", encoding="utf-8", newline="\n") as f:
        f.write(content)


def read_text(rel_path):
    full = os.path.join(ROOT, rel_path.replace("/", os.sep))
    with open(full, "r", encoding="utf-8-sig") as f:
        return f.read()


def href(prefix, path):
    return prefix + path if path else prefix


# ---------------------------------------------------------------- 外链与进度
LEETCODE_PROBLEM = "https://leetcode.cn/problems/%s/"


def leetcode_url(p):
    """题目在原站的地址：优先用数据里的 url 字段，否则按 slug 推导（slug 与 LeetCode 一致）。"""
    u = (p.get("url") or "").strip()
    return u if u else LEETCODE_PROBLEM % p["slug"]


def prog_map_script(site):
    """把 id -> 难度 的映射嵌进页面，前端据此统计进度，不需要后端。"""
    items = ",".join('"%d":"%s"' % (p["id"], p["difficulty"]) for p in site.problems)
    return ('<script type="application/json" id="prog-map">{%s}</script>' % items)


PROG_CARD = """
<section class="prog-card" data-prog data-total="%d">
  <div class="prog-head"><b>我的进度</b><span class="prog-stat" data-prog-stat></span></div>
  <div class="progress"><div class="progress-bar" data-prog-bar></div></div>
  <div class="prog-sub" data-prog-sub>进度存在这台设备的浏览器里，不上传、换设备不同步。</div>
  <div class="prog-diff" data-prog-diff></div>
  <details class="sync" data-sync>
    <summary><span class="sync-title">☁ 跨设备同步</span><span class="sync-state" data-sync-state>未开启</span></summary>
    <div class="sync-body">
      <p class="sync-hint">进度存进你自己的 GitHub Gist（secret，只有你能看）。在
        <a href="https://github.com/settings/tokens/new?scopes=gist&amp;description=hot100" target="_blank" rel="noopener">GitHub 新建 Token</a>
        时只勾 <code>gist</code> 权限，粘贴到下面即可；另一台设备粘同一个 Token 就会自动合并。</p>
      <input class="sync-input" type="password" data-sync-token placeholder="ghp_… 只保存在这台设备" autocomplete="off" spellcheck="false">
      <div class="sync-actions">
        <button class="btn btn-primary" type="button" data-sync-connect>连接并同步</button>
        <button class="btn" type="button" data-sync-now>立即同步</button>
        <button class="btn btn-ghost" type="button" data-sync-off>断开</button>
      </div>
      <p class="sync-msg" data-sync-msg></p>
    </div>
  </details>
</section>
"""


# ---------------------------------------------------------------- 站点外壳
NAV = [("index.html", "首页"), ("topics/index.html", "专题突破"), ("problems.html", "全部题目"),
       ("daily.html", "每日一题"), ("puzzles.html", "面试智力题")]


def render(prefix, title, body, active="", desc=""):
    nav = "".join(
        '<a class="nav-link%s" href="%s">%s</a>'
        % (" is-active" if key == active else "", href(prefix, key), esc(label))
        for key, label in NAV
    )
    return """<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="color-scheme" content="light dark">
<title>{title}</title>
<meta name="description" content="{desc}">
<meta name="theme-color" content="#fbfaf7" media="(prefers-color-scheme: light)">
<meta name="theme-color" content="#14141a" media="(prefers-color-scheme: dark)">
<link rel="icon" href="data:image/svg+xml,<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'><rect width='32' height='32' rx='8' fill='%23b8410e'/><text x='16' y='23' font-size='15' font-family='sans-serif' font-weight='bold' fill='white' text-anchor='middle'>100</text></svg>">
<link rel="stylesheet" href="{prefix}assets/style.css?v={asset_v}">
</head>
<body>
<header class="topbar">
  <div class="topbar-inner">
    <a class="brand" href="{prefix}index.html"><span class="brand-mark">100</span><span class="brand-text">热题手册</span></a>
    <nav class="nav">{nav}</nav>
  </div>
</header>
<main class="wrap">
{body}
</main>
<footer class="foot">
  <p>题目版权归 <a href="https://leetcode.cn/" target="_blank" rel="noopener">LeetCode</a> 所有，本站仅作学习整理。</p>
  <p class="foot-dim">题解与代码为本仓库原创整理 · 每日 08:00 自动发布</p>
</footer>
<script src="{prefix}assets/site.js?v={asset_v}" defer></script>
</body>
</html>
""".format(title=esc(title), desc=esc(desc), prefix=prefix, nav=nav, body=body, asset_v=ASSET_V)


def diff_badge(d):
    return '<span class="badge b-%s">%s</span>' % (d, DIFF_LABEL.get(d, d))


def code_block(code, lang="C++"):
    return (
        '<div class="code">'
        '<div class="code-head"><span class="code-lang">%s</span>'
        '<button class="copy" type="button" data-copy>复制</button></div>'
        '<pre><code class="lang-cpp">%s</code></pre>'
        "</div>" % (esc(lang), esc(code.rstrip("\n")))
    )


# ---------------------------------------------------------------- 数据装载
class Site:
    def __init__(self, today=None):
        self.cfg = load_json(os.path.join(DATA, "site.json"))
        hot = load_json(os.path.join(DATA, "hot100.json"))
        self.topics = hot["topics"]
        self.topic_by_slug = {t["slug"]: t for t in self.topics}
        self.problems = hot["problems"]
        self.by_id = {p["id"]: p for p in self.problems}
        self.content = {}
        pdir = os.path.join(DATA, "problems")
        for name in sorted(os.listdir(pdir)) if os.path.isdir(pdir) else []:
            if not name.endswith(".json"):
                continue
            d = load_json(os.path.join(pdir, name))
            self.content[d["id"]] = d
        self.puzzles = []
        zdir = os.path.join(DATA, "puzzles")
        for name in sorted(os.listdir(zdir)) if os.path.isdir(zdir) else []:
            if name.endswith(".json"):
                self.puzzles.append(load_json(os.path.join(zdir, name)))
        self.puzzles.sort(key=lambda z: (PUZZLE_CATS.index(z["category"])
                                         if z["category"] in PUZZLE_CATS else 99, z["title"]))

        offset = timedelta(hours=self.cfg.get("utc_offset_hours", 8))
        self.today = today or (datetime.now(timezone.utc) + offset).date()
        start = datetime.strptime(self.cfg["start_date"], "%Y-%m-%d").date()
        self.start = start
        self.per_day = int(self.cfg.get("per_day", 2))

        # 每日顺序：专题轮转，专题内 简单 -> 中等 -> 困难，同难度按题号
        queues = []
        for t in self.topics:
            q = [p for p in self.problems if p["topic"] == t["slug"]]
            q.sort(key=lambda p: (DIFF_RANK[p["difficulty"]], p["id"]))
            queues.append(q)
        order = []
        while any(queues):
            for q in queues:
                if q:
                    order.append(q.pop(0))
        self.order = order
        self.days = max(0, (self.today - start).days)
        self.published = min(len(order), max(0, (self.days + 1) * self.per_day))
        self.published_ids = {p["id"] for p in order[: self.published]}

    def day_problems(self, day_index):
        lo = day_index * self.per_day
        return self.order[lo: lo + self.per_day]

    def day_date(self, day_index):
        return self.start + timedelta(days=day_index)


# ---------------------------------------------------------------- 页面：首页
def page_index(site):
    pfx = ""
    c = site.cfg
    n_total = len(site.problems)
    n_done = len(site.content)
    n_pub = site.published
    today_probs = site.day_problems(site.days) if site.days >= 0 else []
    today_str = site.day_date(site.days).strftime("%Y-%m-%d") if site.days >= 0 else ""

    cards = []
    for p in today_probs:
        has = p["id"] in site.content
        cards.append("""
    <a class="today-card" href="problems/%s.html">
      <div class="today-meta">%s <span class="today-id">#%d</span></div>
      <h3>%s</h3>
      <p class="today-tags">%s</p>
      <span class="today-more">%s</span>
    </a>""" % (p["slug"], diff_badge(p["difficulty"]), p["id"], esc(p["title"]),
               esc(" · ".join(site.topic_by_slug[p["topic"]]["name"] for _ in [0])),
               "读题解 →" if has else "题解整理中"))

    topic_cards = []
    for t in site.topics:
        pl = [p for p in site.problems if p["topic"] == t["slug"]]
        topic_cards.append("""
    <a class="topic-card" href="topics/%s.html">
      <div class="topic-head"><span class="topic-name">%s</span><span class="topic-en">%s</span></div>
      <p class="topic-desc">%s</p>
      <div class="topic-foot"><span class="topic-count">%d 题</span></div>
    </a>""" % (t["slug"], esc(t["name"]), esc(t["en"]), esc(t["desc"]), len(pl)))

    body = """
<section class="hero">
  <p class="hero-kicker">LeetCode Top 100 Liked · 中文精讲</p>
  <h1>%s</h1>
  <p class="hero-sub">%s</p>
  <div class="stats">
    <div class="stat"><b>%d</b><span>道精讲</span></div>
    <div class="stat"><b>%d</b><span>个专题</span></div>
    <div class="stat"><b>%d</b><span>道智力题</span></div>
  </div>
  <div class="hero-actions">
    <a class="btn btn-primary" href="daily.html">看今日一题</a>
    <a class="btn" href="problems.html">全部题目</a>
  </div>
</section>

<section class="block">
  <div class="block-head"><h2>今日一题</h2><span class="block-date">%s · 第 %d/%d 天</span></div>
  <div class="today-grid">%s</div>
</section>

<section class="block">
  <div class="block-head"><h2>按专题突破</h2><a class="block-more" href="topics/index.html">全部专题 →</a></div>
  <div class="topic-grid">%s</div>
</section>

<section class="block">
  <div class="block-head"><h2>怎么用这个站</h2></div>
  <ol class="steps">
    <li><b>按专题刷</b>：一个专题内从简单到困难，先把同一类套路吃透，再换下一个专题。</li>
    <li><b>跟着每日一题</b>：每天 08:00 自动推 2 道（专题轮转，专题内由易到难），坚持 50 天刚好过完 100 道。</li>
    <li><b>补面试智力题</b>：算法之外的"思维题"单独成册，面试前一晚翻一遍就够。</li>
  </ol>
</section>
""" % (esc(c["title"]), esc(c["subtitle"]), n_total, len(site.topics), len(site.puzzles),
       today_str, max(1, site.days + 1), max(1, (len(site.order) + site.per_day - 1) // site.per_day),
       "".join(cards) or '<p class="empty">今天还没有发布内容。</p>',
       "".join(topic_cards))

    body = body.replace(
        '<section class="block">\n  <div class="block-head"><h2>今日一题</h2>',
        (PROG_CARD % n_total)
        + '<section class="block">\n  <div class="block-head"><h2>今日一题</h2>')
    body += prog_map_script(site)
    return render(pfx, c["title"], body, active="index.html", desc=c["subtitle"])


# ---------------------------------------------------------------- 页面：专题
def page_topics_index(site):
    pfx = "../"
    rows = []
    for t in site.topics:
        pl = [p for p in site.problems if p["topic"] == t["slug"]]
        items = "".join(
            '<li><a href="../problems/%s.html"><span class="li-id">%d</span>'
            "<span class=\"li-title\">%s</span>%s</a></li>"
            % (p["slug"], p["id"], esc(p["title"]), diff_badge(p["difficulty"]))
            for p in sorted(pl, key=lambda x: (DIFF_RANK[x["difficulty"]], x["id"]))
        )
        rows.append("""
  <section class="topic-sec" id="%s">
    <div class="topic-sec-head">
      <h2>%s <span class="topic-en">%s</span></h2>
      <span class="topic-count">%d 题</span>
    </div>
    <p class="topic-desc">%s</p>
    <ul class="q-list">%s</ul>
  </section>""" % (t["slug"], esc(t["name"]), esc(t["en"]), len(pl), esc(t["desc"]), items))

    body = """
<section class="page-head">
  <h1>专题突破</h1>
  <p>同一类题连着刷，套路才会长在手上。每个专题都是「简单 → 中等 → 困难」的顺序。</p>
</section>
%s
""" % "".join(rows)
    return render(pfx, "专题突破 · " + site.cfg["title"], body, active="topics/index.html")


def page_topic(site, t):
    pfx = "../"
    pl = sorted([p for p in site.problems if p["topic"] == t["slug"]],
                key=lambda x: (DIFF_RANK[x["difficulty"]], x["id"]))
    total = len(pl)

    cards = []
    for p in pl:
        has = p["id"] in site.content
        tags = ""
        if has:
            tags = esc(" · ".join(site.content[p["id"]].get("tags", [])))
        cards.append("""
  <a class="pc" href="../problems/%s.html" data-pid="%d">
    <div class="pc-top">%s<span class="pc-id">#%d</span>%s</div>
    <h3>%s</h3>
    <p class="pc-sub">%s</p>
    <span class="pc-arrow">%s</span>
  </a>""" % (p["slug"], p["id"], diff_badge(p["difficulty"]), p["id"],
             '<span class="pc-id">%s</span>' % esc(p["title_en"]) if p.get("title_en") else "",
             esc(p["title"]), tags or "&nbsp;", "读题解 →" if has else "整理中"))

    body = """
<section class="page-head">
  <a class="crumb" href="index.html">专题突破</a>
  <h1>%s <span class="topic-en">%s</span></h1>
  <p>%s</p>
  <p class="progress-txt">共 %d 题，按 简单 → 中等 → 困难 排列 · 已完成 <b data-prog-topic>0</b> / %d 题</p>
</section>
<div class="pc-grid">%s</div>
""" % (esc(t["name"]), esc(t["en"]), esc(t["desc"]), total, total, "".join(cards))
    return render(pfx, "%s · %s" % (t["name"], site.cfg["title"]), body,
                  active="topics/index.html")


# ---------------------------------------------------------------- 页面：题目
def page_problem(site, p):
    pfx = "../"
    t = site.topic_by_slug[p["topic"]]
    d = site.content.get(p["id"])
    if not d:
        warnings.append("缺少题解内容: #%d %s" % (p["id"], p["slug"]))
        body = """
<section class="page-head">
  <a class="crumb" href="../topics/%s.html">%s</a>
  <h1>%s <span class="q-num">#%d</span></h1>
  <p class="empty">这道题的题解还在整理中，稍后自动发布。</p>
</section>
""" % (t["slug"], esc(t["name"]), esc(p["title"]), p["id"])
        return render(pfx, "%s · %s" % (p["title"], site.cfg["title"]), body)

    approaches = d.get("approaches") or []
    ap_html = []
    for i, a in enumerate(approaches, 1):
        cpp_rel = "data/code/%d-%s.%d.cpp" % (p["id"], p["slug"], i)
        code = read_text(cpp_rel) if os.path.isfile(os.path.join(ROOT, cpp_rel)) else ""
        if not code:
            warnings.append("缺少代码: %s" % cpp_rel)
        ap_html.append("""
  <article class="ap" id="ap%d">
    <div class="ap-head">
      <span class="ap-no">解法 %d</span>
      <h3>%s</h3>
    </div>
    <p class="ap-idea">%s</p>
    <p class="ap-cx"><span>复杂度</span>%s</p>
    %s
  </article>""" % (i, i, esc(a["name"]), esc(a.get("idea", "")), esc(a.get("complexity", "")),
                   code_block(code) if code else '<p class="empty">代码整理中。</p>'))

    same = sorted([x for x in site.problems if x["topic"] == p["topic"]],
                  key=lambda x: (DIFF_RANK[x["difficulty"]], x["id"]))
    idx = [x["id"] for x in same].index(p["id"])
    prev_p = same[idx - 1] if idx > 0 else None
    next_p = same[idx + 1] if idx + 1 < len(same) else None
    pn = []
    if prev_p:
        pn.append('<a class="pn" href="%s.html"><span>← 上一篇</span><b>%s</b></a>'
                  % (prev_p["slug"], esc(prev_p["title"])))
    if next_p:
        pn.append('<a class="pn pn-next" href="%s.html"><span>下一篇 →</span><b>%s</b></a>'
                  % (next_p["slug"], esc(next_p["title"])))

    tags = "".join('<span class="tag">%s</span>' % esc(x) for x in d.get("tags", []))
    pitfalls = "".join("<li>%s</li>" % esc(x) for x in d.get("pitfalls", []))
    followups = "".join("<li>%s</li>" % esc(x) for x in d.get("followups", []))

    body = """
<section class="q-head">
  <a class="crumb" href="../topics/%s.html">%s</a>
  <h1>%s <span class="q-num">#%d</span></h1>
  <div class="q-meta">%s<span class="q-en">%s</span></div>
  <div class="q-tags">%s</div>
  <p class="q-brief">%s</p>
  <div class="q-links">
    <a class="btn btn-ghost" href="%s" target="_blank" rel="noopener">在 LeetCode 打开 ↗</a>
    <button class="btn btn-done" type="button" data-toggle-done data-pid="%s" data-on="✓ 已完成 · 点此取消" data-off="标记为已完成">标记为已完成</button>
  </div>
</section>

<section class="block">
  <h2 class="h2">题眼在哪</h2>
  <div class="prose">%s</div>
</section>

<section class="block">
  <h2 class="h2">解法演进</h2>
  <div class="ap-nav">%s</div>
  %s
</section>

<section class="block">
  <h2 class="h2">面试推荐</h2>
  <div class="callout">%s</div>
</section>

<section class="block two-col">
  <div>
    <h2 class="h2">容易踩的坑</h2>
    <ul class="bullet">%s</ul>
  </div>
  <div>
    <h2 class="h2">追问</h2>
    <ul class="bullet">%s</ul>
  </div>
</section>

<nav class="pn-wrap">%s</nav>
""" % (t["slug"], esc(t["name"]), esc(p["title"]), p["id"], diff_badge(p["difficulty"]),
       esc(p.get("title_en", "")), tags, esc(d.get("brief", "")), esc(leetcode_url(p)),
       p["id"],
       paras(d.get("insight", [])),
       "".join('<a href="#ap%d">%d</a>' % (i, i) for i in range(1, len(approaches) + 1)),
       "".join(ap_html), esc(d.get("best", "")), pitfalls, followups, "".join(pn))

    return render(pfx, "%s %s · %s" % (p["title"], p.get("title_en", ""), site.cfg["title"]),
                  body, active="problems.html")


# ---------------------------------------------------------------- 页面：全部题目
def page_problems(site):
    pfx = ""
    rows = []
    for p in sorted(site.problems, key=lambda x: x["id"]):
        t = site.topic_by_slug[p["topic"]]
        d = site.content.get(p["id"], {})
        tags = " ".join(d.get("tags", []))
        rows.append(
            '<tr data-pid="%d" data-diff="%s" data-topic="%s" data-text="%s %s %s">'
            '<td class="c-check"><button class="dot" type="button" data-toggle-done data-pid="%d"'
            ' aria-label="标记为已完成" title="标记为已完成"></button></td>'
            '<td class="c-id">%d</td>'
            '<td class="c-title"><a href="problems/%s.html">%s</a>'
            '<span class="c-en">%s</span></td>'
            '<td class="c-diff">%s</td>'
            '<td class="c-topic">%s</td>'
            '<td class="c-tags">%s</td></tr>'
            % (p["id"], p["difficulty"], p["topic"], esc(p["title"]).lower(),
               esc(p.get("title_en", "")).lower(), esc(tags).lower(),
               p["id"], p["id"], p["slug"], esc(p["title"]), esc(p.get("title_en", "")),
               diff_badge(p["difficulty"]), esc(t["name"]), esc(tags))
        )

    topic_opts = "".join('<option value="%s">%s</option>' % (t["slug"], esc(t["name"]))
                         for t in site.topics)

    body = """
<section class="page-head">
  <h1>全部题目</h1>
  <p>共 %d 道，可按难度、专题筛选，或直接搜索题号与标题。</p>
</section>
<div class="filter">
  <input id="q" class="filter-input" type="search" placeholder="搜索题号 / 中文名 / 英文名 / 标签…" autocomplete="off">
  <select id="f-diff" class="filter-sel">
    <option value="">全部难度</option>
    <option value="easy">简单</option>
    <option value="medium">中等</option>
    <option value="hard">困难</option>
  </select>
  <select id="f-topic" class="filter-sel">
    <option value="">全部专题</option>
    %s
  </select>
  <select id="f-state" class="filter-sel">
    <option value="">全部状态</option>
    <option value="todo">未完成</option>
    <option value="done">已完成</option>
  </select>
</div>
<p class="filter-count" id="count"></p>
<div class="table-wrap">
<table class="q-table">
  <thead><tr><th>#</th><th>题目</th><th>难度</th><th>专题</th><th>标签</th></tr></thead>
  <tbody id="rows">%s</tbody>
</table>
</div>
<noscript><p class="empty">筛选需要 JavaScript；不带筛选的完整列表见上方表格（默认全部展示）。</p></noscript>
""" % (len(site.problems), topic_opts, "".join(rows))
    body = body.replace('<div class="table-wrap">',
                        PROG_CARD % len(site.problems) + '<div class="table-wrap">')
    body = body.replace('<thead><tr><th>#</th>',
                        '<thead><tr><th class="c-check">✓</th><th>#</th>')
    body += prog_map_script(site)
    return render(pfx, "全部题目 · " + site.cfg["title"], body, active="problems.html")


# ---------------------------------------------------------------- 页面：每日一题
def page_daily(site):
    pfx = ""
    blocks = []
    for di in range(site.days, -1, -1):
        probs = site.day_problems(di)
        if not probs:
            continue
        date = site.day_date(di)
        label = "今天" if di == site.days else date.strftime("%m月%d日")
        items = []
        for p in probs:
            has = p["id"] in site.content
            items.append("""
    <a class="daily-item" href="problems/%s.html" data-pid="%d">
      <span class="daily-id">#%d</span>
      <span class="daily-title">%s</span>
      %s
      <span class="daily-go">%s</span>
    </a>""" % (p["slug"], p["id"], p["id"], esc(p["title"]), diff_badge(p["difficulty"]),
               "→" if has else "整理中"))
        blocks.append("""
  <section class="daily-day%s">
    <div class="daily-date"><b>%s</b><span>%s</span></div>
    <div class="daily-list">%s</div>
  </section>""" % (" is-today" if di == site.days else "", label,
                   date.strftime("%Y-%m-%d"), "".join(items)))

    body = """
<section class="page-head">
  <h1>每日一题</h1>
  <p>每天 08:00 自动发布 2 道（按专题轮转，同一专题内从易到难）。第 1 天是 %s，第 %d 天走完全部 100 道。</p>
</section>
%s
""" % (site.start.strftime("%Y-%m-%d"), len(site.order) // site.per_day, "".join(blocks))
    return render(pfx, "每日一题 · " + site.cfg["title"], body, active="daily.html")


# ---------------------------------------------------------------- 页面：智力题
def page_puzzles(site):
    pfx = ""
    groups = []
    for cat in PUZZLE_CATS:
        zs = [z for z in site.puzzles if z["category"] == cat]
        if not zs:
            continue
        cards = "".join("""
    <a class="pz" href="puzzles/%s.html">
      <h3>%s</h3>
      <p>%s</p>
      <span class="pz-meta">%s · 点击看分析</span>
    </a>""" % (z["slug"], esc(z["title"]),
              esc((z.get("question") or [""])[0])[:64] + "…",
              DIFF_LABEL.get(z["difficulty"], z["difficulty"]))
            for z in zs)
        groups.append("""
  <section class="block">
    <div class="block-head"><h2>%s</h2><span class="block-date">%d 题</span></div>
    <div class="pz-grid">%s</div>
  </section>""" % (esc(cat), len(zs), cards))

    body = """
<section class="page-head">
  <h1>面试智力题</h1>
  <p>共 %d 道。不是脑筋急转弯合集，每道都写清「在考什么思维模型」和「为什么这样构造」。建议先自己想 5 分钟再展开答案。</p>
</section>
%s
""" % (len(site.puzzles), "".join(groups))
    return render(pfx, "面试智力题 · " + site.cfg["title"], body, active="puzzles.html")


def page_puzzle(site, z):
    pfx = "../"
    kp = "".join("<li>%s</li>" % esc(x) for x in z.get("key_points", []))
    vr = ""
    if z.get("variants"):
        vr = '<h2 class="h2">变体</h2><ul class="bullet">%s</ul>' % "".join(
            "<li>%s</li>" % esc(x) for x in z["variants"])
    body = """
<section class="q-head">
  <a class="crumb" href="../puzzles.html">面试智力题</a>
  <h1>%s</h1>
  <div class="q-meta">%s<span class="q-en">%s</span></div>
  <div class="prose q-question">%s</div>
</section>

<section class="block">
  <h2 class="h2">这题在考什么</h2>
  <div class="prose">%s</div>
</section>

<details class="answer">
  <summary>展开答案</summary>
  <div class="prose">%s</div>
</details>

<section class="block">
  <h2 class="h2">可迁移的思维</h2>
  <ul class="bullet">%s</ul>
  %s
</section>
""" % (esc(z["title"]), diff_badge(z["difficulty"]), esc(z["category"]),
       paras(z.get("question", [])), paras(z.get("analysis", [])),
       paras(z.get("answer", [])), kp, vr)
    return render(pfx, "%s · %s" % (z["title"], site.cfg["title"]), body, active="puzzles.html")


# ---------------------------------------------------------------- 校验
def verify_links():
    bad = []
    for dirpath, _, files in os.walk(ROOT):
        if os.sep + "data" in dirpath or os.sep + ".git" in dirpath:
            continue
        for name in files:
            if not name.endswith(".html"):
                continue
            full = os.path.join(dirpath, name)
            rel = os.path.relpath(full, ROOT).replace(os.sep, "/")
            body = open(full, "r", encoding="utf-8").read()
            for m in re.finditer(r'(?:href|src)="([^"]+)"', body):
                u = m.group(1)
                if u.startswith(("http://", "https://", "mailto:", "#", "data:")):
                    continue
                target = os.path.normpath(
                    os.path.join(os.path.dirname(full), u.split("#")[0].split("?")[0]))
                if not os.path.exists(target):
                    bad.append("%s -> %s" % (rel, u))
    return bad


# ---------------------------------------------------------------- 主流程
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--strict", action="store_true")
    ap.add_argument("--date", default=None)
    ap.add_argument("--no-verify", action="store_true")
    a = ap.parse_args()

    today = datetime.strptime(a.date, "%Y-%m-%d").date() if a.date else None
    site = Site(today)

    write_file("index.html", page_index(site))
    write_file("topics/index.html", page_topics_index(site))
    for t in site.topics:
        write_file("topics/%s.html" % t["slug"], page_topic(site, t))
    for p in site.problems:
        write_file("problems/%s.html" % p["slug"], page_problem(site, p))
    write_file("problems.html", page_problems(site))
    write_file("daily.html", page_daily(site))
    write_file("puzzles.html", page_puzzles(site))
    for z in site.puzzles:
        write_file("puzzles/%s.html" % z["slug"], page_puzzle(site, z))

    missing = [p for p in site.problems if p["id"] not in site.content]
    print("生成完成：%d 个专题、%d 道题（题解 %d/100）、%d 道智力题、已发布 %d 题"
          % (len(site.topics), len(site.problems), len(site.content),
             len(site.puzzles), site.published))
    print("今天：%s（第 %d 天）" % (site.today.isoformat(), site.days + 1))
    for w in warnings:
        print("  ! " + w)

    if not a.no_verify:
        bad = verify_links()
        if bad:
            print("站内链接异常 %d 处：" % len(bad))
            for b in bad[:20]:
                print("  - " + b)
            if a.strict:
                return 1
        else:
            print("站内链接自检通过")

    if a.strict and (missing or len(site.content) < len(site.problems)):
        print("strict 模式：题解不完整，退出码 1")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
