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

  /* ---------------- 刷题进度：只存在本机 localStorage，不上传 ---------------- */
  var PKEY = "hot100.progress.v1";
  var pmem = null;

  function pLoad() {
    if (pmem) return pmem;
    pmem = {};
    try {
      var raw = window.localStorage.getItem(PKEY);
      if (raw) {
        var o = JSON.parse(raw);
        if (o && typeof o === "object" && !(o instanceof Array)) pmem = o;
      }
    } catch (e) { pmem = {}; }
    return pmem;
  }

  function pSave() {
    try { window.localStorage.setItem(PKEY, JSON.stringify(pmem || {})); } catch (e) { /* 隐私模式忽略 */ }
  }

  function pHas(obj, k) { return Object.prototype.hasOwnProperty.call(obj, k); }

  function pAll() {
    var el = document.getElementById("prog-map");
    if (!el) return null;
    try { return JSON.parse(el.textContent || el.innerHTML || "null"); } catch (e) { return null; }
  }

  function pDoneCount(all) {
    var m = pLoad(), n = 0, k;
    for (k in m) {
      if (!pHas(m, k)) continue;
      if (all && !pHas(all, k)) continue;
      n++;
    }
    return n;
  }

  function pSet(id, on) {
    var m = pLoad();
    if (on) { m[id] = Date.now(); } else { delete m[id]; }
    pSave();
  }

  function renderStats() {
    var all = pAll();
    var cards = document.querySelectorAll("[data-prog]");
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
          sub.textContent = "还没开始。点列表左侧的圆圈，或题目页的「标记为已完成」即可记录。";
        } else if (done >= total) {
          sub.textContent = "100 道全部完成，去复习一下薄弱专题吧。";
        } else {
          sub.textContent = "已完成 " + pct + "%，还剩 " + (total - done) + " 道。进度存在本机浏览器，不上传。";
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
            if (m[k]) c++;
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
      var on = !!m[pid];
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
        var on = !pLoad()[pid];
        pSet(pid, on);
        refreshProgress();
        notify();
        return;
      }
      var r = ev.target.closest ? ev.target.closest("[data-prog-reset]") : null;
      if (r) {
        ev.preventDefault();
        if (window.confirm("清空这台设备上的刷题进度？此操作不可撤销。")) {
          pmem = {};
          pSave();
          refreshProgress();
          notify();
        }
      }
    });

    window.addEventListener("storage", function (e) {
      if (e.key === PKEY) {
        pmem = null;
        refreshProgress();
        notify();
      }
    });

    refreshProgress();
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
    bindFilter();
  }

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", init);
  } else {
    init();
  }
})();
