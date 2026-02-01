#!/usr/bin/env python3
"""
修复 compile_commands.json 中的路径问题
"""

import json
import os
import sys
from pathlib import Path

def fix_compile_commands(input_file, output_file):
    """
    修复 compile_commands.json 中的路径问题
    """
    print(f"读取文件: {input_file}")
    
    with open(input_file, 'r', encoding='utf-8') as f:
        compile_commands = json.load(f)
    
    print(f"找到 {len(compile_commands)} 个编译命令")
    
    fixed_count = 0
    
    for command in compile_commands:
        # 修复 arguments 中的路径
        if 'arguments' in command:
            for i, arg in enumerate(command['arguments']):
                if arg.startswith('-I'):
                    # 修复包含路径
                    old_path = arg[2:]  # 去掉 -I
                    new_path = fix_path(old_path)
                    if new_path != old_path:
                        command['arguments'][i] = f"-I{new_path}"
                        fixed_count += 1
                elif arg.startswith('-o') and i + 1 < len(command['arguments']):
                    # 修复输出文件路径
                    old_path = command['arguments'][i + 1]
                    new_path = fix_path(old_path)
                    if new_path != old_path:
                        command['arguments'][i + 1] = new_path
                        fixed_count += 1
                elif not arg.startswith('-') and arg.endswith('.c') or arg.endswith('.cpp'):
                    # 修复源文件路径
                    old_path = arg
                    new_path = fix_path(old_path)
                    if new_path != old_path:
                        command['arguments'][i] = new_path
                        fixed_count += 1
        
        # 修复 file 字段
        if 'file' in command:
            old_file = command['file']
            new_file = fix_path(old_file)
            if new_file != old_file:
                command['file'] = new_file
                fixed_count += 1
        
        # 修复 directory 字段
        if 'directory' in command:
            old_dir = command['directory']
            new_dir = fix_path(old_dir)
            if new_dir != old_dir:
                command['directory'] = new_dir
                fixed_count += 1
    
    # 写入修复后的文件
    with open(output_file, 'w', encoding='utf-8') as f:
        json.dump(compile_commands, f, indent=2, ensure_ascii=False)
    
    print(f"修复了 {fixed_count} 个路径")
    print(f"输出文件: {output_file}")

def fix_path(path):
    """
    修复单个路径
    """
    # 修复多余的斜杠
    path = path.replace('///', '/')
    path = path.replace('//', '/')
    
    # 修复相对路径
    if path.startswith('../zubax_chibios/'):
        # 确保路径正确
        path = path.replace('../zubax_chibios/', '../zubax_chibios/')
    
    return path

def main():
    if len(sys.argv) != 3:
        print("用法: python3 fix_compile_commands.py <input_file> <output_file>")
        sys.exit(1)
    
    input_file = sys.argv[1]
    output_file = sys.argv[2]
    
    if not os.path.exists(input_file):
        print(f"错误: 输入文件 {input_file} 不存在")
        sys.exit(1)
    
    fix_compile_commands(input_file, output_file)

if __name__ == "__main__":
    main() 