/* 热题手册 —— 交互增强：代码高亮、复制、题目筛选。全部离线，无外部依赖。 */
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

  function bindFilter() {
    var rows = document.querySelectorAll("#rows tr");
    if (!rows.length) return;
    var input = document.getElementById("q");
    var fd = document.getElementById("f-diff");
    var ft = document.getElementById("f-topic");
    var count = document.getElementById("count");
    var total = rows.length;

    function apply() {
      var q = (input && input.value || "").trim().toLowerCase();
      var d = fd && fd.value || "";
      var t = ft && ft.value || "";
      var shown = 0;
      for (var i = 0; i < rows.length; i++) {
        var r = rows[i];
        var ok = (!d || r.getAttribute("data-diff") === d)
          && (!t || r.getAttribute("data-topic") === t)
          && (!q || (r.getAttribute("data-text") || "").indexOf(q) !== -1);
        r.classList.toggle("is-hidden", !ok);
        if (ok) shown++;
      }
      if (count) count.textContent = q || d || t ? "筛选出 " + shown + " / " + total + " 道" : "共 " + total + " 道";
    }

    [input, fd, ft].forEach(function (el) {
      if (el) el.addEventListener("input", apply);
      if (el) el.addEventListener("change", apply);
    });
    apply();
  }

  function init() {
    paint();
    bindCopy();
    bindFilter();
  }

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", init);
  } else {
    init();
  }
})();
