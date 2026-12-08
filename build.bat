@echo off
chcp 65001 > nul
echo ==========================================
echo   通知公告工作室 - 编译脚本
echo ==========================================

where gcc > nul 2> nul
if errorlevel 1 (
    echo [错误] 没有找到 gcc，请先安装 MinGW 或使用 Dev-C++ 编译。
    pause
    exit /b 1
)

echo 正在编译 main.c notice.c ...
gcc -std=c11 -Wall -Wextra -O2 main.c notice.c -o notice-studio.exe

if errorlevel 1 (
    echo.
    echo [失败] 编译出错，请查看上面的提示信息。
    pause
    exit /b 1
)

echo.
echo [成功] 已生成 notice-studio.exe
echo 直接运行 notice-studio.exe 即可。
pause
