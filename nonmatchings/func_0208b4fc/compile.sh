#!/usr/bin/env bash
set -euo pipefail
INPUT="$(realpath "$1")"
OUTPUT="$(realpath "$3")"
cd ~/Documents/GrokBot/sj/.forge/worktrees/M2-T956
tools/wibo tools/mwccarm/2.0/sp1p5/mwccarm.exe -O4,p -proc arm946e -enum int -lang c99 -Cpp_exceptions off -interworking -gccinc -nolink -msgstyle gcc -sym on -i include -i src -c "$INPUT" -o "$OUTPUT"