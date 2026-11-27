/* 热题手册 —— 交互增强：代码高亮、复制、题目筛选、刷题进度。全部离线，无外部依赖。 */
(function () {
  "use strict";

  var KW = ("alignas alignof and asm auto break case catch class const constexpr const_cast "
    + "continue decltype default delete do dynamic_cast else enum explicit export extern "
    + "false for friend goto if inline mutable namespace new noexcept not nullptr operator "
    + "or private protected public register reinterpret_cast return sizeof static "
    + "static_assert static_cast struct switch template this throw true try typedef typeid "
    + "typename union unsigned using virtual volatile while override final").split(" ");

  var TYPE = ("bool char double float int long short signed unsigned void wchar_t size_t "
    + "int8_t int16_t int32_t int64_t uint8_t uint16_t uint32_t uint64_t string vector map "
    + "unordered_map set unordered_set multiset queue priority_queue stack deque pair tuple "
    + "array list forward_list bitset function TreeNode ListNode Node").split(" ");

  var KW_SET = Object.create(null);
  KW.forEach(function (k) { KW_SET[k] = 1; });
  var TYPE_SET = Object.create(null);
  TYPE.forEach(function (k) { TYPE_SET[k] = 1; });

  function escHtml(s) {
    return s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
  }

  var TOKEN = new RegExp([
    "(\\/\\/[^\\n]*|\\/\\*[\\s\\S]*?\\*\\/)",   // 1 注释
    "(\"(?:\\\\.|[^\"\\\\])*\")",               // 2 字符串
    "('(?:\\\\.|[^'\\\\])*')",                  // 3 字符
    "(^[ \\t]*#[^\\n]*)",                       // 4 预处理
    "(\\b\\d+(?:\\.\\d+)?(?:[uUlLfF]+)?\\b)",   // 5 数字
    "([A-Za-z_]\\w*)"                           // 6 标识符
  ].join("|"), "gm");

  function highlight(code) {
    var out = "", last = 0, m;
    TOKEN.lastIndex = 0;
    while ((m = TOKEN.exec(code)) !== null) {
      out += escHtml(code.slice(last, m.index));
      if (m[1]) {
        out += '<span class="tk-cmt">' + escHtml(m[1]) + "</span>";
      } else if (m[2] || m[3]) {
        out += '<span class="tk-str">' + escHtml(m[2] || m[3]) + "</span>";
      } else if (m[4]) {
        out += '<span class="tk-pp">' + escHtml(m[4]) + "</span>";
      } else if (m[5]) {
        out += '<span class="tk-num">' + escHtml(m[5]) + "</span>";
      } else {
        var w = m[6];
        if (KW_SET[w]) {
          out += '<span class="tk-kw">' + w + "</span>";
        } else if (TYPE_SET[w]) {
          out += '<span class="tk-type">' + w + "</span>";
        } else if (code.charAt(TOKEN.lastIndex) === "(") {
          out += '<span class="tk-fn">' + w + "</span>";
        } else {
          out += escHtml(w);
        }
      }
      last = TOKEN.lastIndex;
    }
    out += escHtml(code.slice(last));
    return out;
  }

  function paint() {
    var nodes = document.querySelectorAll("pre code.lang-cpp");
    for (var i = 0; i < nodes.length; i++) {
      var el = nodes[i];
      if (el.getAttribute("data-hl") === "1") continue;
      try {
        el.innerHTML = highlight(el.textContent);
        el.setAttribute("data-hl", "1");
      } catch (e) {
        /* 高亮失败就保留纯文本，不影响阅读 */
      }
    }
  }

  function bindCopy() {
    document.addEventListener("click", function (ev) {
      var btn = ev.target.closest ? ev.target.closest("[data-copy]") : null;
      if (!btn) return;
      var box = btn.closest(".code");
      var codeEl = box && box.querySelector("code");
      if (!codeEl) return;
      var text = codeEl.textContent;
      var done = function () {
        btn.textContent = "已复制";
        btn.classList.add("is-done");
        setTimeout(function () {
          btn.textContent = "复制";
          btn.classList.remove("is-done");
        }, 1600);
      };
      if (navigator.clipboard && navigator.clipboard.writeText) {
        navigator.clipboard.writeText(text).then(done, function () { legacy(text, done); });
      } else {
        legacy(text, done);
      }
    });
  }

  function legacy(text, done) {
    var ta = document.createElement("textarea");
    ta.value = text;
    ta.setAttribute("readonly", "");
    ta.style.position = "fixed";
    ta.style.top = "-1000px";
    document.body.appendChild(ta);
    ta.select();
    try { document.execCommand("copy"); done(); } catch (e) { /* ignore */ }
    document.body.removeChild(ta);
  }

  /* ---------------- 刷题进度：本机 localStorage + 可选 GitHub Gist 跨设备同步 ---------------- */
  var PKEY = "hot100.progress.v1";   // 旧格式 id -> 时间戳，只用于迁移
  var MKEY = "hot100.marks.v2";      // 新格式 id -> { s: 1|0, t: 时间戳 }
  var SKEY = "hot100.sync.v1";       // 同步配置 token / gistId / last
  var GFILE = "hot100-progress.json";
  var GH = "https://api.github.com";
  var pmem = null;
  var sconf = null;
  var pushTimer = null;

  function pHas(obj, k) { return Object.prototype.hasOwnProperty.call(obj, k); }

  function normMarks(obj) {
    var out = {}, k, v;
    if (!obj || typeof obj !== "object") return out;
    for (k in obj) {
      if (!pHas(obj, k)) continue;
      v = obj[k];
      if (typeof v === "number") {
        out[k] = { s: 1, t: v };                       // 兼容 v1
      } else if (v && (v.s === 0 || v.s === 1)) {
        out[k] = { s: v.s, t: +v.t || 0 };
      }
    }
    return out;
  }

  /* 两端合并：同一个 id 取时间戳更新的那条（s=0 表示取消，也能跨设备生效） */
  function mergeMarks(a, b) {
    var out = {}, k;
    a = normMarks(a);
    b = normMarks(b);
    for (k in a) { if (pHas(a, k)) out[k] = a[k]; }
    for (k in b) {
      if (!pHas(b, k)) continue;
      if (!out[k] || (b[k].t || 0) > (out[k].t || 0)) out[k] = b[k];
    }
    return out;
  }

  function pLoad() {
    if (pmem) return pmem;
    pmem = {};
    try {
      var raw = window.localStorage.getItem(MKEY);
      if (raw) {
        pmem = normMarks(JSON.parse(raw));
      } else {
        var old = window.localStorage.getItem(PKEY);
        if (old) {
          pmem = normMarks(JSON.parse(old));
          window.localStorage.setItem(MKEY, JSON.stringify(pmem));
        }
      }
    } catch (e) { pmem = {}; }
    return pmem;
  }

  function pSave() {
    try { window.localStorage.setItem(MKEY, JSON.stringify(pmem || {})); } catch (e) { /* 隐私模式忽略 */ }
  }

  function isDone(id) {
    var m = pLoad()[id];
    return !!(m && m.s === 1);
  }

  function pSet(id, on) {
    var m = pLoad();
    m[id] = { s: on ? 1 : 0, t: Date.now() };
    pSave();
  }

  function pAll() {
    var el = document.getElementById("prog-map");
    if (!el) return null;
    try { return JSON.parse(el.textContent || el.innerHTML || "null"); } catch (e) { return null; }
  }

  function pDoneCount(all) {
    var m = pLoad(), n = 0, k;
    for (k in m) {
      if (!pHas(m, k)) continue;
      if (!m[k] || m[k].s !== 1) continue;
      if (all && !pHas(all, k)) continue;
      n++;
    }
    return n;
  }

  /* ---- 同步配置与 GitHub REST 调用 ---- */
  function sLoad() {
    if (sconf) return sconf;
    try {
      var raw = window.localStorage.getItem(SKEY);
      sconf = raw ? JSON.parse(raw) : null;
    } catch (e) { sconf = null; }
    return sconf;
  }

  function sSave() {
    try {
      if (sconf) { window.localStorage.setItem(SKEY, JSON.stringify(sconf)); }
      else { window.localStorage.removeItem(SKEY); }
    } catch (e) {}
  }

  function syncReady() { var c = sLoad(); return !!(c && c.token); }

  function ghApi(method, path, body) {
    var c = sLoad();
    var opt = {
      method: method,
      cache: "no-store",
      headers: {
        "Authorization": "Bearer " + c.token,
        "Accept": "application/vnd.github+json"
      }
    };
    if (body) {
      opt.headers["Content-Type"] = "application/json";
      opt.body = JSON.stringify(body);
    }
    return window.fetch(GH + path, opt).then(function (r) {
      return r.text().then(function (txt) {
        var data = null;
        try { data = txt ? JSON.parse(txt) : null; } catch (e) { data = null; }
        if (!r.ok) {
          var err = new Error((data && data.message) || ("HTTP " + r.status));
          err.status = r.status;
          throw err;
        }
        return data;
      });
    });
  }

  function ghFindGist() {
    return ghApi("GET", "/gists?per_page=100").then(function (list) {
      for (var i = 0; i < (list || []).length; i++) {
        var f = list[i].files || {};
        if (pHas(f, GFILE)) return list[i];
      }
      return null;
    });
  }

  function ghReadGist(id) {
    return ghApi("GET", "/gists/" + id).then(function (g) {
      var f = g && g.files && g.files[GFILE];
      if (!f) return { marks: {}, gist: g };
      if (f.truncated && f.raw_url) {
        return window.fetch(f.raw_url, { cache: "no-store" })
          .then(function (r) { return r.text(); })
          .then(function (t) {
            var o = null;
            try { o = JSON.parse(t); } catch (e) { o = null; }
            return { marks: (o && o.marks) || {}, gist: g };
          });
      }
      var data = null;
      try { data = JSON.parse(f.content || "{}"); } catch (e) { data = null; }
      return { marks: (data && data.marks) || {}, gist: g };
    });
  }

  function ghWriteGist(id, marks) {
    var files = {};
    files[GFILE] = { content: JSON.stringify({ version: 2, updated: Date.now(), marks: marks }) };
    if (id) return ghApi("PATCH", "/gists/" + id, { files: files });
    return ghApi("POST", "/gists", {
      description: "hot100 刷题进度（自动维护，勿手动改）",
      public: false,
      files: files
    });
  }

  function setSyncState(kind, text) {
    var els = document.querySelectorAll("[data-sync-state]");
    for (var i = 0; i < els.length; i++) {
      els[i].textContent = text;
      els[i].className = "sync-state st-" + kind;
    }
  }

  function setSyncMsg(text) {
    var els = document.querySelectorAll("[data-sync-msg]");
    for (var i = 0; i < els.length; i++) els[i].textContent = text || "";
  }

  function hhmm(ts) {
    var d = new Date(ts);
    function p(n) { return (n < 10 ? "0" : "") + n; }
    return p(d.getHours()) + ":" + p(d.getMinutes());
  }

  function errText(e) {
    if (!e) return "未知错误";
    if (e.status === 401) return "Token 无效或已过期，请重新生成（只需 gist 权限）。";
    if (e.status === 403) return "Token 权限不足：创建时需要勾选 gist。";
    if (e.status === 404) return "找不到 Gist，可能被删了；点「连接并同步」会重新建一个。";
    if (e.status === 422) return "Gist 内容被拒绝，可能太大或格式异常。";
    if (e.message && e.message.indexOf("Failed to fetch") >= 0) return "网络请求失败：检查网络或代理后重试。";
    return (e.message || "请求失败") + (e.status ? "（HTTP " + e.status + "）" : "");
  }

  function syncNow() {
    var c = sLoad();
    if (!c || !c.token) return;
    if (typeof window.fetch !== "function") { setSyncState("err", "浏览器不支持"); return; }
    setSyncState("busy", "同步中…");

    var chain = c.gistId
      ? Promise.resolve(c.gistId)
      : ghFindGist().then(function (g) {
          if (g) return g.id;
          return ghWriteGist(null, pLoad()).then(function (ng) {
            c.gistId = ng.id;
            sSave();
            return ng.id;
          });
        });

    chain.then(function (id) {
      return ghReadGist(id).then(function (res) {
        var remote = normMarks(res.marks);
        var merged = mergeMarks(pLoad(), remote);
        pmem = merged;
        pSave();
        refreshProgress();
        notify();
        if (JSON.stringify(merged) !== JSON.stringify(remote)) {
          return ghWriteGist(id, merged);
        }
        return null;
      }).then(function () {
        c.last = Date.now();
        sSave();
        setSyncState("ok", "已同步 " + hhmm(c.last));
        setSyncMsg("已同步到 Gist " + c.gistId + "，其他设备粘同一个 Token 即可合并。");
      });
    }).catch(function (e) {
      setSyncState("err", "同步失败");
      setSyncMsg(errText(e));
    });
  }

  function schedulePush() {
    if (!syncReady()) return;
    if (pushTimer) window.clearTimeout(pushTimer);
    pushTimer = window.setTimeout(function () {
      pushTimer = null;
      syncNow();
    }, 1800);
  }

  function renderStats() {
    var all = pAll();
    var cards = document.querySelectorAll("[data-prog]");
    var synced = syncReady();
    for (var i = 0; i < cards.length; i++) {
      var card = cards[i];
      var total = all ? Object.keys(all).length
        : parseInt(card.getAttribute("data-total") || "0", 10);
      var done = pDoneCount(all);
      var pct = total ? Math.round(done * 100 / total) : 0;

      var bar = card.querySelector("[data-prog-bar]");
      if (bar) bar.style.width = pct + "%";

      var stat = card.querySelector("[data-prog-stat]");
      if (stat) stat.textContent = done + " / " + total + " 道";

      var sub = card.querySelector("[data-prog-sub]");
      if (sub) {
        if (!done) {
          sub.textContent = synced
            ? "还没开始。点圆圈标记，进度会自动同步到你的 Gist。"
            : "还没开始。点列表左侧的圆圈，或题目页的「标记为已完成」即可记录。";
        } else if (done >= total) {
          sub.textContent = "100 道全部完成，去复习一下薄弱专题吧。"
            + (synced ? " 已开启跨设备同步。" : "");
        } else {
          sub.textContent = "已完成 " + pct + "%，还剩 " + (total - done) + " 道"
            + (synced ? " · 已开启跨设备同步。" : "。进度存在本机浏览器，不上传。");
        }
      }

      var diff = card.querySelector("[data-prog-diff]");
      if (diff && all) {
        var order = ["easy", "medium", "hard"];
        var label = { easy: "简单", medium: "中等", hard: "困难" };
        var m = pLoad(), out = [], k;
        for (var j = 0; j < order.length; j++) {
          var d = order[j], t = 0, c = 0;
          for (k in all) {
            if (!pHas(all, k) || all[k] !== d) continue;
            t++;
            if (m[k] && m[k].s === 1) c++;
          }
          out.push('<span class="pd-item pd-' + d + '">' + label[d]
            + " <b>" + c + "</b>/" + t + "</span>");
        }
        diff.innerHTML = out.join("");
      }
    }

    var tEls = document.querySelectorAll("[data-prog-topic]");
    for (var q = 0; q < tEls.length; q++) {
      tEls[q].textContent = document.querySelectorAll(".pc.is-done").length;
    }
  }

  function refreshProgress() {
    var m = pLoad();
    var nodes = document.querySelectorAll("[data-pid]");
    for (var i = 0; i < nodes.length; i++) {
      var n = nodes[i];
      var pid = n.getAttribute("data-pid");
      var on = !!(m[pid] && m[pid].s === 1);
      if (on) { n.classList.add("is-done"); } else { n.classList.remove("is-done"); }
      if (n.hasAttribute("data-toggle-done")) {
        n.setAttribute("aria-pressed", on ? "true" : "false");
        var tOn = n.getAttribute("data-on"), tOff = n.getAttribute("data-off");
        if (tOn && tOff) n.textContent = on ? tOn : tOff;
      }
    }
    renderStats();
  }

  function notify() {
    document.dispatchEvent(new CustomEvent("hot100:progress"));
  }

  function bindProgress() {
    document.addEventListener("click", function (ev) {
      var t = ev.target.closest ? ev.target.closest("[data-toggle-done]") : null;
      if (t) {
        ev.preventDefault();
        var pid = t.getAttribute("data-pid");
        pSet(pid, !isDone(pid));
        refreshProgress();
        notify();
        schedulePush();
      }
    });

    window.addEventListener("storage", function (e) {
      if (e.key === MKEY || e.key === SKEY) {
        pmem = null;
        sconf = null;
        refreshProgress();
        notify();
      }
    });

    refreshProgress();
  }

  function bindSync() {
    var panel = document.querySelector("[data-sync]");
    var c = sLoad();
    if (panel && c && c.token) {
      setSyncState("ok", c.last ? "已同步 " + hhmm(c.last) : "已连接");
      setSyncMsg(c.gistId ? "已连接 Gist " + c.gistId + "。" : "已连接，正在准备 Gist…");
      var inp0 = panel.querySelector("[data-sync-token]");
      if (inp0) inp0.setAttribute("placeholder", "已保存 Token（重新粘贴可更换）");
    }

    document.addEventListener("click", function (ev) {
      if (!ev.target.closest) return;
      var b = ev.target.closest("[data-sync-connect],[data-sync-now],[data-sync-off]");
      if (!b) return;
      ev.preventDefault();
      ev.stopPropagation();

      if (b.hasAttribute("data-sync-connect")) {
        var inp = document.querySelector("[data-sync-token]");
        var tk = ((inp && inp.value) || "").trim();
        if (!tk) { setSyncMsg("先把 Token 粘进来。"); return; }
        sconf = { token: tk, gistId: null, last: 0 };
        sSave();
        if (inp) { inp.value = ""; inp.setAttribute("placeholder", "已保存 Token（重新粘贴可更换）"); }
        setSyncState("busy", "校验中…");
        setSyncMsg("正在校验 Token…");
        ghApi("GET", "/user").then(function (u) {
          setSyncMsg("已连接账号 " + ((u && u.login) || "") + "，正在同步…");
          syncNow();
        }).catch(function (e) {
          sconf = null;
          sSave();
          setSyncState("err", "连接失败");
          setSyncMsg(errText(e));
          refreshProgress();
        });
        return;
      }

      if (b.hasAttribute("data-sync-now")) { syncNow(); return; }

      if (b.hasAttribute("data-sync-off")) {
        if (!window.confirm("断开同步？本机进度会保留，但不再上传。")) return;
        sconf = null;
        sSave();
        var panel2 = document.querySelector("[data-sync]");
        var inp2 = panel2 && panel2.querySelector("[data-sync-token]");
        if (inp2) inp2.setAttribute("placeholder", "ghp_… 只保存在这台设备");
        setSyncState("off", "未开启");
        setSyncMsg("已断开。重新粘贴 Token 可以再连上。");
        refreshProgress();
      }
    });

    if (syncReady()) {
      window.setTimeout(syncNow, 600);
    }
  }

  function bindFilter() {
    var rows = document.querySelectorAll("#rows tr");
    if (!rows.length) return;
    var input = document.getElementById("q");
    var fd = document.getElementById("f-diff");
    var ft = document.getElementById("f-topic");
    var fs = document.getElementById("f-state");
    var count = document.getElementById("count");
    var total = rows.length;

    function apply() {
      var q = (input && input.value || "").trim().toLowerCase();
      var d = fd && fd.value || "";
      var t = ft && ft.value || "";
      var st = fs && fs.value || "";
      var shown = 0;
      for (var i = 0; i < rows.length; i++) {
        var r = rows[i];
        var done = r.classList.contains("is-done");
        var ok = (!d || r.getAttribute("data-diff") === d)
          && (!t || r.getAttribute("data-topic") === t)
          && (!q || (r.getAttribute("data-text") || "").indexOf(q) !== -1)
          && (!st || (st === "done") === done);
        r.classList.toggle("is-hidden", !ok);
        if (ok) shown++;
      }
      if (count) {
        count.textContent = q || d || t || st
          ? "筛选出 " + shown + " / " + total + " 道"
          : "共 " + total + " 道";
      }
    }

    [input, fd, ft, fs].forEach(function (el) {
      if (!el) return;
      el.addEventListener("input", apply);
      el.addEventListener("change", apply);
    });
    document.addEventListener("hot100:progress", apply);
    apply();
  }

  function init() {
    paint();
    bindCopy();
    try {
      bindProgress();
    } catch (e) {
      /* 进度功能失败不影响阅读与筛选 */
    }
    try {
      bindSync();
    } catch (e) {
      /* 同步失败不影响本地进度 */
    }
    bindFilter();
  }

  /* 供排查/自测使用的钩子（不参与业务逻辑） */
  window.__hot100 = {
    mergeMarks: mergeMarks,
    normMarks: normMarks,
    isDone: isDone,
    syncNow: syncNow
  };

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", init);
  } else {
    init();
  }
})();
