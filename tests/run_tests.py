#!/usr/bin/env python3
"""Portable g++ fallback when CMake is not installed."""
from pathlib import Path
import subprocess
import sys
root = Path(__file__).resolve().parents[1]
build = root / 'build'
build.mkdir(exist_ok=True)
sanitize = '--sanitize' in sys.argv[1:]
suffix = '_san' if sanitize else ''
flags = ['g++', '-std=c++17', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-I' + str(root / 'src')]
flags += ['-g', '-O1', '-fno-omit-frame-pointer', '-fsanitize=address,undefined', '-no-pie'] if sanitize else ['-O2']
core = [str(p) for p in sorted((root / 'src').glob('*.cpp')) if p.name != 'main.cpp']
for main, name in [('src/main.cpp', 'rescue_sim'), ('tests/test_core.cpp', 'rescue_tests')]:
    subprocess.run([*flags, str(root / main), *core, '-o', str(build / (name + suffix))], check=True)
subprocess.run([str(build / ('rescue_tests' + suffix))], cwd=root, check=True)
subprocess.run([sys.executable, str(root / 'tests/regression.py'), str(build / ('rescue_sim' + suffix))], cwd=root, check=True)
