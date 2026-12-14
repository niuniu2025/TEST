#include <iostream>
#include <cmath>
#include <vector>
#include <graphics.h>
#include <Windows.h>
using namespace std;

bool isPrime(long long n) {
    // 1. 处理小于 2 的数（0, 1, 负数都不是素数）
    if (n < 2) return false;

    // 2. 2 是唯一的偶素数
    if (n == 2) return true;

    // 3. 排除其他偶数
    if (n % 2 == 0) return false;

    // 4. 从 3 开始，只检查奇数因子，直到 i > n/i (即 i > sqrt(n))
    // 使用 n / i 而不是 i * i <= n，是为了防止 i*i 溢出
    for (long long i = 3; i <= n / i; i += 2) {
        if (n % i == 0) return false;
    }

    return true;
}
long long countPrime(long long start, long long end)
{
    long long num = 0;
    for (long long i = start; i < end; i++) {
        if (isPrime(i))
            num++;
    }
    return num;
}
int main() {
    int sx = GetSystemMetrics(SM_CXSCREEN) * 0.8;
    int sy = GetSystemMetrics(SM_CYSCREEN) * 0.8;
    HWND h=initgraph(sx, sy);
    SetWindowPos(h, NULL, sx / 0.8 * 0.1, sy / 0.8 * 0.1, 0, 0, SWP_NOSIZE);
    setlinecolor(WHITE);

    line(50, 0, 50, sy);
    line(0, sy-50, sx, sy-50);

    for (long long i = 0; i <= 1000000; i++) {
        int basex = 50;
        int basey = sy - 50;
        long long num = countPrime(i * 100, (i + 1) * 100);
        putpixel(basex+i, basey-num*10, WHITE);
    }
    system("pause");
    closegraph();
	return 0;
}