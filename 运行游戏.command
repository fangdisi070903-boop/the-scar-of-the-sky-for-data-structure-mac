#!/bin/zsh
cd -- "${0:A:h}" || exit 1
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"
if ! command -v python3 >/dev/null || ! xcrun --find clang >/dev/null 2>&1; then
  print '需要 Python 3 和 Apple 命令行工具。可在终端执行 xcode-select --install 安装命令行工具。'
  [[ -t 0 ]] && read -r '?按回车退出'
  exit 1
fi
export CC=/usr/bin/clang
export SDKROOT="$(xcrun --sdk macosx --show-sdk-path)"
head -n 1 先读我.txt
print '请保留终端窗口，退出游戏时按 Ctrl+C。'
python3 -B -u run.py "$@"
result=$?
if (( result != 0 && result != 130 )) && [[ -t 0 && $# == 0 ]]; then read -r '?按回车退出'; fi
exit $result
