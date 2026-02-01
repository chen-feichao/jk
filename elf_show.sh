#!/usr/bin/env bash
set -e

# 固定总容量（字节）
FLASH_TOTAL=489472    # 例：478 KiB
RAM_TOTAL=261888      # 例：256 KiB - 栈等保留后的可用

ELF="${1:?用法: elf_show.sh <ELF路径>}"

arm-none-eabi-size -d "$ELF" | awk -v F="$FLASH_TOTAL" -v R="$RAM_TOTAL" '
NR==2 {
  flash=$1+$2; ram=$2+$3;
  printf "Memory region         Used Size  Region Size  %%age Used\n";
  printf "           flash: %11d B %11d B %10.2f%%\n", flash, F, flash*100/F;
  printf "             ram: %11d B %11d B %10.2f%%\n", ram,   R, ram*100/R;
}'