#!/bin/bash

# 编译程序
echo "正在编译 main.cpp..."
g++ -O2 main.cpp -o main
if [ $? -ne 0 ]; then
    echo "编译失败！"
    exit 1
fi
echo "编译成功！"
echo ""

# 运行 10 个测试
for i in {0..9}; do
    echo "========== 测试 $i =========="
    input_file="data/GCP/in/$i.txt"
    output_file="data/GCP/out/$i.txt"
    
    if [ ! -f "$input_file" ]; then
        echo "错误：文件 $input_file 不存在"
        continue
    fi
    
    # 创建临时的 main.cpp，修改输入输出路径
    sed "s|data/GCP/in/0.txt|$input_file|g; s|tmp.txt|$output_file|g" main.cpp > main_temp.cpp
    
    # 编译临时文件
    g++ -O2 main_temp.cpp -o main_temp 2>/dev/null
    if [ $? -ne 0 ]; then
        echo "编译测试 $i 失败！"
        rm -f main_temp.cpp
        continue
    fi
    
    # 运行程序
    ./main_temp
    
    echo "输入文件: $input_file"
    echo "输出文件: $output_file"
    if [ -f "$output_file" ]; then
        echo "输出内容 (前5行):"
        head -5 "$output_file"
    fi
    echo ""
done

# 清理临时文件
rm -f main_temp main_temp.cpp

echo "所有测试完成！输出文件已保存在 data/GCP/out/0.txt 到 data/GCP/out/9.txt"
