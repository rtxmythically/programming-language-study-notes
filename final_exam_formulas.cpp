/*
 * 程式語言（一）期末考常見公式與萬用骨架（C++17）
 * ------------------------------------------------------------
 * 【交卷前必查 5 大扣分地雷】
 * 1. 遞迴括號內絕不寫 i-- / i++，一律寫 i - 1 / i + 1（否則傳舊值無窮遞迴）。
 * 2. void 遞迴終止條件必加 return;；會變動的變數全放參數列，初值從 main 傳。
 * 3. int/long long 遞迴必有「兩條 return」；階乘、乘積數列、10 位數反轉用 long long。
 *    題目要求用遞迴若偷用 for/while 會扣一半。
 * 4. 整數陣列用迴圈 cin >> a[i]，結束條件 i >= n；手寫 char 陣列尾端補 c[k] = '\0';。
 *    strstr 完必先檢查 if (p1 == NULL || p2 == NULL) 再印，跳過 [st] 用 p1 + 4。
 * 5. 回傳 int* 時 main 用 int *res = func(...); 再印 res[i]；struct 結尾加分號 ;；
 *    用 malloc 配 struct 時字串欄位必用 char[]，不可用 string。
 * ------------------------------------------------------------
 */

#include <bits/stdc++.h>
using namespace std;

// ============================================================
// 1. 遞迴二元搜尋（binary_search.c）
//    已排序陣列找 target，找到回傳 0-based 索引，找不到回傳 -1
// ============================================================
int binarySearch(int a[], int lo, int hi, int target) {
    if (lo > hi) return -1;
    int mid = (lo + hi) / 2;
    if (a[mid] == target) return mid;
    if (target < a[mid]) return binarySearch(a, lo, mid - 1, target);
    return binarySearch(a, mid + 1, hi, target);
}

// ============================================================
// 2. 遞迴全排列（第 15 週 #2 / perm）
//    三行口訣：交換 -> 遞迴 pos + 1 -> 換回來
// ============================================================
void permute(string &s, int pos, int len) {
    if (pos == len) {
        cout << s << " ";
        return;
    }
    for (int i = pos; i < len; i++) {
        swap(s[pos], s[i]);
        permute(s, pos + 1, len);
        swap(s[pos], s[i]);
    }
}

// ============================================================
// 3. 遞迴所有子集合 Power Set（第 15 週 #3，空集合印 NULL）
//    兩行口訣：選這個字 / 不選這個字
// ============================================================
void subsets(string s, int len, int idx, string cur) {
    if (idx == len) {
        if (cur == "") cout << "NULL ";
        else cout << cur << " ";
        return;
    }
    subsets(s, len, idx + 1, cur + s[idx]);  // 選
    subsets(s, len, idx + 1, cur);           // 不選
}

// ============================================================
// 4. int / long long 遞迴速記（兩條 return 鐵則）
// ============================================================
int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

long long fact(int n) {
    if (n <= 1) return 1;
    return n * fact(n - 1);
}

long long fib(int n) {
    if (n <= 2) return 1;
    return fib(n - 1) + fib(n - 2);
}

long long prodSeq(int n) {
    if (n == 1) return 1;
    if (n == 2) return 2;
    return prodSeq(n - 1) * prodSeq(n - 2);
}

int digitSum(int a) {
    if (a < 10) return a;
    return a % 10 + digitSum(a / 10);
}

// ============================================================
// 5. while 四步翻 void 遞迴（次方 / 數字反轉 / 乘法表 / 質數）
// ============================================================
void PowerCalc(long long x, int n, long long ans) {
    if (n == 0) {
        cout << ans << "\n";
        return;
    }
    PowerCalc(x, n - 1, ans * x);
}

void reverseNum(long long a, long long ans) {
    if (a == 0) {
        cout << ans << "\n";
        return;
    }
    int temp = a % 10;
    a /= 10;
    ans = ans * 10 + temp;
    reverseNum(a, ans);
}

void mulTable(int x, int y, int a, int b) {
    if (x > b) return;
    cout << x << "x" << y << "=" << x * y << " ";
    if (y < b) mulTable(x, y + 1, a, b);
    else {
        cout << "\n";
        mulTable(x + 1, a, a, b);
    }
}

void isPrime(int n, int i) {
    if (n < 2) {
        cout << "No\n";
        return;
    }
    if (i * i > n) {
        cout << "Yes\n";
        return;
    }
    if (n % i == 0) {
        cout << "No\n";
        return;
    }
    isPrime(n, i + 1);
}

// ============================================================
// 6. malloc 動態字串 ＋ 字元頻率降序重排（6 google -> gole）
// ============================================================
void freqSortDemo(int n, const char *sample) {
    char *s = (char *)malloc((n + 1) * sizeof(char));
    strcpy(s, sample);  // 考試時改成：cin >> s;

    int cnt[256] = {0};
    for (int i = 0; i < n && s[i] != '\0'; i++) {
        cnt[(unsigned char)s[i]]++;
    }
    for (int k = n; k >= 1; k--) {
        for (int i = 0; i < n && s[i] != '\0'; i++) {
            if (cnt[(unsigned char)s[i]] == k) {
                cout << s[i];
                cnt[(unsigned char)s[i]] = 0;
            }
        }
    }
    cout << "\n";
    free(s);
}

// ============================================================
// 7. strstr 擷取 [st]..[ed] ＋ strtok 逗號分割
// ============================================================
void strstrDemo(char a[]) {
    char *p1 = strstr(a, "[st]");
    char *p2 = strstr(a, "[ed]");
    if (p1 == NULL || p2 == NULL) {
        cout << "Not found\n";
        return;
    }
    char *walk = p1 + 4;
    while (walk < p2) {
        cout << *walk;
        walk++;
    }
    cout << "\n";
}

void strtokDemo(char s[]) {
    char *tok = strtok(s, ",");
    while (tok != NULL) {
        cout << tok << "\n";
        tok = strtok(NULL, ",");
    }
}

// ============================================================
// 8. 指標 swap / 多值回傳 / 回傳 int* / 動態二維轉置 / struct 對調
// ============================================================
void swapVal(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void calcRect(int w, int h, int *area, int *peri) {
    *area = w * h;
    *peri = 2 * (w + h);
}

int* doubleArray(int *a, int n) {
    for (int i = 0; i < n; i++) a[i] = a[i] * 2;
    return a;
}

void transpose2DDemo(int r, int c) {
    int **a = (int **)malloc(r * sizeof(int *));
    for (int i = 0; i < r; i++) a[i] = (int *)malloc(c * sizeof(int));

    int v = 1;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            a[i][j] = v++;  // 考試時改成：cin >> a[i][j];

    // 轉置輸出（c 列 r 行，元素為 a[i][j] 對應轉置後的 b[j][i]）
    for (int j = 0; j < c; j++) {
        for (int i = 0; i < r; i++) cout << a[i][j] << " ";
        cout << "\n";
    }

    for (int i = 0; i < r; i++) free(a[i]);
    free(a);
}

struct Student {
    char name[50];
    int score;
};

void swapStudent(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

// ============================================================
// main：快速測試以上全部公式（可直接編譯執行驗證輸出）
// ============================================================
int main() {
    int arr[] = {2, 5, 8, 11, 14};
    cout << "1. binarySearch(11) = " << binarySearch(arr, 0, 4, 11) << "\n";

    string p = "XYZ";
    cout << "2. permute(XYZ) = ";
    permute(p, 0, p.size());
    cout << "\n";

    cout << "3. subsets(XYZ) = ";
    subsets("XYZ", 3, 0, "");
    cout << "\n";

    cout << "4. gcd(48,18)=" << gcd(48, 18)
         << " fact(5)=" << fact(5)
         << " fib(7)=" << fib(7)
         << " prodSeq(6)=" << prodSeq(6)
         << " digitSum(1234)=" << digitSum(1234) << "\n";

    cout << "5. PowerCalc(2,10) = ";
    PowerCalc(2, 10, 1);
    cout << "   reverseNum(1235) = ";
    reverseNum(1235, 0);
    cout << "   isPrime(17) = ";
    isPrime(17, 2);
    cout << "   mulTable(2..3):\n";
    mulTable(2, 2, 2, 3);

    cout << "6. freqSort(google) = ";
    freqSortDemo(6, "google");

    char tag[] = "De[st]part[ed]ment";
    cout << "7. strstr = ";
    strstrDemo(tag);
    char csv[] = "Hi,TKU,CSIE";
    cout << "   strtok:\n";
    strtokDemo(csv);

    int x = 10, y = 20, area, peri;
    swapVal(&x, &y);
    calcRect(5, 3, &area, &peri);
    int nums[] = {1, 2, 3, 4};
    int *res = doubleArray(nums, 4);
    cout << "8. swap=" << x << "," << y << " rect=" << area << "," << peri << " double=";
    for (int i = 0; i < 4; i++) cout << res[i] << " ";
    cout << "\n   transpose 2x3 -> 3x2:\n";
    transpose2DDemo(2, 3);

    Student s1 = {"Alice", 85}, s2 = {"Bob", 92};
    Student *sp = &s1;
    sp->score += 5;
    swapStudent(&s1, &s2);
    cout << "   struct swap: " << s1.name << " " << s1.score
         << " / " << s2.name << " " << s2.score << "\n";
    return 0;
}
