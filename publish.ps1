# 一键发布脚本（PowerShell）
#
# 作用：本地校验 → 重新生成站点 → 提交 → 推送到 GitHub。
# 第一次使用前：把 $Repo 改成你自己的仓库地址，并确保已经 git init 过（见 README）。

$ErrorActionPreference = "Stop"
$Repo = "https://github.com/chanfun-ren/hot100.git"   # ← 改成你的仓库
$env:PYTHONIOENCODING = "utf-8"

Set-Location $PSScriptRoot

Write-Host "[1/4] 校验内容..." -ForegroundColor Cyan
python tools/check_content.py --all
if ($LASTEXITCODE -ne 0) { throw "内容校验失败，先修内容再发布" }

Write-Host "[2/4] 生成站点..." -ForegroundColor Cyan
python build.py --strict
if ($LASTEXITCODE -ne 0) { throw "构建失败" }

Write-Host "[3/4] 提交..." -ForegroundColor Cyan
if (-not (Test-Path ".git")) { git init -b main }
git add -A
$changed = git status --porcelain
if ($changed) {
  git commit -m "chore: update site $(Get-Date -Format 'yyyy-MM-dd HH:mm')"
} else {
  Write-Host "没有变化，跳过提交"
}

Write-Host "[4/4] 推送..." -ForegroundColor Cyan
git remote get-url origin 2>$null
if ($LASTEXITCODE -ne 0) { git remote add origin $Repo }
git push -u origin main
Write-Host "完成。等 1~2 分钟让 GitHub Pages 重新部署。" -ForegroundColor Green
