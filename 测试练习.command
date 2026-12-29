#!/bin/zsh
cd -- "${0:A:h}" || exit 1
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"
number="$1"
if [[ -z "$number" ]]; then read -r 'number?输入题号 01 至 18，按回车测试  '; fi
python3 -B - "$number" <<'PY'
from pathlib import Path
import re, subprocess, sys, tempfile
arg=sys.argv[1].strip()
if arg in ('6','7','06','07'):
    sys.exit(subprocess.run([sys.executable,'-B','stack/judge_stairs.py',arg]).returncode)
if not re.fullmatch(r'0?[1-9]|1[0-8]',arg):
    sys.exit("请输入 01 至 18 之间的题号。")
number=int(arg)
for test in sorted(Path('.').glob('*/test_*.c')):
    if re.search(r'^\s*\{\s*'+str(number)+r'\s*,\s*"',test.read_text(encoding='utf-8'),re.M):
        break
else:
    sys.exit("未找到本题测试文件。请检查解压目录。")
module=test.parent.name
print(f'正在编译第 {number:02d} 题，模块 {module}',flush=True)
with tempfile.TemporaryDirectory() as d:
    exe=Path(d)/'check'
    cmd=['xcrun','clang','-std=c11','-O0','-DONLY='+module,
         'check.c',f'{module}/{module}.c',str(test),'-lm','-o',str(exe)]
    if number==10: cmd[2:2]=['-include','linked_list/save_probe.h']
    if subprocess.run(cmd).returncode:
        sys.exit("编译失败，请检查上方的文件名和行号。")
    try:
        status=subprocess.run([str(exe),str(number)],timeout=3).returncode
        if not status and number in (17,18):
            print("自动配药（选做）" if number==17 else "90 秒剪辑（选做）", flush=True)
            try:
                bonus=subprocess.run([str(exe),str(number),'--auto' if number==17 else '--cut'],timeout=3).returncode
            except subprocess.TimeoutExpired:
                bonus=1
            if bonus: print("进阶未通过，必做已通过。")
        sys.exit(status)
    except subprocess.TimeoutExpired:
        sys.exit("运行超时，请检查循环和递归。")
PY
result=$?
if [[ -t 0 && $# == 0 ]]; then read -r '?按回车退出'; fi
exit $result
