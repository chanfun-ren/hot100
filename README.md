# 热题 100 · 刷题手册

LeetCode 热题 100 的中文精讲站点：按 17 个专题分类、每题多解法演进 + 优雅 C++ 实现，
外加 20 道面试智力题。每天 08:00 由 GitHub Actions 自动推送 2 道「每日一题」。

**线上地址（已部署）**
- 主地址：<https://chanfun.top/hot100/>
- `https://chanfun-ren.github.io/hot100/` 会 301 跳转到上面（因为账号的用户站绑了自定义域名 `chanfun.top`）

**关于自定义域名**：`chanfun.top` 是 GitHub Pages 的用户站（博客）域名，本仓库是「项目站」，
通过路径 `/hot100/` 挂同一域名下，和博客互不影响。**不要在本仓库加 `CNAME` 文件或设置自定义域名**，
否则会和用户站的域名配置打架。

---

## 一、5 分钟上线（第一次需要你手动做一次）

本目录已经是一个完整的静态站点 + 数据工程，`build.py` 生成的全部 HTML 已提交在根目录，
所以 **GitHub Pages 不需要任何构建配置**，选「Deploy from a branch」即可。

```powershell
cd C:\Users\chanfun\Documents\deepseek-harness\default-workspace\hot100

git init -b main
git add -A
git commit -m "feat: 热题100 刷题手册（100 题精讲 + 每日一题 + 面试智力题）"

# 在 GitHub 网页上先建一个空仓库（不要勾选 README / .gitignore），然后：
git remote add origin https://github.com/chanfun-ren/hot100.git
git push -u origin main
```

然后在仓库页面：**Settings → Pages → Build and deployment**
- Source 选 `Deploy from a branch`
- Branch 选 `main`，目录选 `/ (root)`，点 Save

等 1~2 分钟，访问 `https://chanfun-ren.github.io/hot100/`。
手机浏览器打开同一个地址即可，建议「添加到主屏幕」。

> 用 SSH 的话把 remote 换成 `git@github.com:chanfun-ren/hot100.git`。
> 仓库名不是 `hot100` 也不用改代码：站点内全部是相对链接。

## 二、每日自动发布是怎么工作的

`.github/workflows/daily.yml` 每天 00:10 UTC（北京 08:10）跑一次：

1. `python build.py --strict` 重新生成全站；
2. 「当天是第几天」由 `data/site.json` 里的 `start_date` 算出来，第 N 天就发布
   `N × per_day` 道题（默认每天 2 道，50 天走完 100 道）；
3. 有变化才 commit + push，Pages 自动重新部署。

**它是幂等的**：一天内手动多跑几次结果完全一样，不会重复发布。
想改节奏，改 `data/site.json`：

| 字段 | 含义 |
|---|---|
| `start_date` | 第 1 天发布日期（`YYYY-MM-DD`） |
| `per_day` | 每天发布几道（默认 2） |
| `utc_offset_hours` | 以哪个时区判定「今天」，默认 8（北京时间） |

改完 `start_date` 会让每日进度重新起算，历史归档日期也会跟着变，慎用。

也可以随时手动触发一次：仓库 **Actions → daily-publish → Run workflow**。

## 三、本地预览

```powershell
cd C:\Users\chanfun\Documents\deepseek-harness\default-workspace\hot100
$env:PYTHONIOENCODING='utf-8'
python build.py                      # 生成全站
python -m http.server 8080           # 然后浏览器打开 http://127.0.0.1:8080
```

`python build.py --date 2026-12-25` 可以预览「到了那天」站点长什么样。

## 四、目录结构

```
.
├── build.py                  # 静态站点生成器（只用标准库）
├── data/
│   ├── site.json             # 站点标题、起始日期、每天几道
│   ├── hot100.json           # 100 道题的权威元数据（题号/slug/难度/专题）
│   ├── schema.md             # 题解内容格式规范
│   ├── problems/<id>.json    # 每题：题眼、多解法分析、复杂度、易错点、追问
│   ├── code/<id>-<slug>.N.cpp# 每题每个解法一个可直接提交的 C++ 文件
│   └── puzzles/<slug>.json   # 面试智力题
├── tools/check_content.py    # 内容校验器（CI/写作时用）
├── assets/                   # 样式与交互（无外部依赖，离线可用）
├── .github/workflows/daily.yml
└── *.html                    # 生成产物，直接由 Pages 托管
```

## 五、内容是怎么保证质量的

- `tools/check_content.py` 会卡：字段完整性、文本必须单行、≥2 个解法、
  每个解法必须有对应 `.cpp`、代码里必须有 `class Solution`、花括号配平、
  出现 `TODO`/`...`/`略` 直接判失败。
- `tools/compile_check.sh` 会在 Linux/WSL 里用 g++ 对全部 270 个 C++ 解法做编译校验
  （预编译头 + 并行，约 15 秒）。当前结果：**270/270 通过**。
  在 WSL 里跑：`bash tools/compile_check.sh`
- `build.py` 每次构建都会做站内链接自检，死链会被报出来。
- `--strict` 下只要有一道题缺题解，CI 就不会发布。

重新校验全部内容：

```powershell
python tools/check_content.py --all
```

## 六、想加题 / 改内容

1. 在 `data/hot100.json` 的 `problems` 里加一条元数据（`id` 建议接在最后）；
2. 按 `data/schema.md` 写 `data/problems/<id>.json` 和 `data/code/<id>-<slug>.N.cpp`；
3. `python tools/check_content.py data/problems/<id>.json` 跑到 `OK`；
4. `python build.py` 重新生成。

## 七、许可

题目描述与测试用例版权归 [LeetCode](https://leetcode.cn/) 所有，本站仅做学习整理；
题解、代码与站点代码可自由用于个人学习。
