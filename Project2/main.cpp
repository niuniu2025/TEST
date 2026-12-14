#include <iostream>

using namespace std;
typedef int (*compare)(const void* key1, const void* key2);
int compare_int(const void* k1, const void* k2) {
	const int* p1 = (const int*)k1;
	const int* p2 = (const int*)k2;
	return *p1 - *p2;
}
int char_cmp(const void* k1, const void* k2) {
	const char* c1 = (const char*)k1;
	const char* c2 = (const char*)k2;
	return *c1 - *c2;
}
int BinarySearch(void* sorted,int elemSize, int len, int search,compare cmp) {
	int left = 0, right = len - 1, mid = 0;
	while (left <= right) {
		mid = left + (right - left) / 2;
		if (cmp((char*)sorted+mid*elemSize, &search)==0)
			return mid;
		else if (cmp((char*)sorted + mid * elemSize, &search) >0) {
			right = mid - 1;
		}
		else if (cmp((char*)sorted + mid * elemSize, &search) <0) {
			left = mid + 1;
		}
	}
	return -1;
}
void test1()
{
	char arr[] = { 'a','b','c','d','e','f','g','h','i','j','k','l','m','n' };
	char searchs[] = { 'a','f','x','y','g' };
	for (auto c : searchs) {
		int idx = BinarySearch(arr, 1, _countof(arr), c, char_cmp);
		cout << c << "的位置在:" << idx << endl;
	}
	system("pause");
}
void test2() {
	int a100 = 0;// 1元硬币 100分
	int a50 = 0; // 5角  50分
	int a10 = 0; // 1角 10分
	int a5 = 0; // 5分;
	int cnt = 0;// 方案的总数
	// 以上4种硬币总共20枚,他们构成10元,求组合方式
	// 采用穷举法,  a100 最多10枚 , a50 最多20枚, a10 和a也最多20枚
	int total = 1000;
	for (a100 = 0; a100 <= total/100; a100++) {
		for (a50 = 0; a50 <= (total - a100 * 100)/50; a50++) {
			for (a10 = 0; a10 <= (total-a100*100-a50*50)/10; a10++) {
				for (a5 = 0; a5 <= (total - a100 * 100 - a50 * 50-a10*10)/5; a5++) {
					if (a100 * 100 + a50 * 50 + a10 * 10 + a5 * 5 == total&&a100+a50+a10+a5==20) {
						printf("1元的硬币%d枚,5角的硬币%d枚,1角的硬币%d枚,5分的硬币%d枚\n", a100, a50, a10, a5);
						cnt++;
					}
				}
			}
		}
	}
	cout << "总共有" << cnt << "种方案" << endl;


	system("pause");
}
int main()
{
	test2();
	return 0;
}