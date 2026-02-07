#!/bin/bash
# 快速运行 clang-tidy 的脚本

# 获取脚本所在目录
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/build/debug/"

# 获取 CPU 核心数
NPROC=$(nproc)

# 快速模式 - 使用精简配置
if [[ "$1" == "--fast" ]]; then
    shift
    run-clang-tidy-21 -p="${BUILD_DIR}" -j"${NPROC}" -quiet -config-file="${SCRIPT_DIR}/.clang-tidy-fast" "$@" 2>&1 | grep -v "warnings generated"
# 带修复功能
elif [[ "$1" == "--fix" ]] || [[ "$1" == "-f" ]]; then
    run-clang-tidy-21 -p="${BUILD_DIR}" -j"${NPROC}" -quiet -fix -format "${@:2}" 2>&1 | grep -v "warnings generated"
# 只检查不修复
else
    run-clang-tidy-21 -p="${BUILD_DIR}" -j"${NPROC}" -quiet "$@" 2>&1 | grep -v "warnings generated"
fi