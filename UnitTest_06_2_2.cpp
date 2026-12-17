// UnitTest_06_2_2.cpp
// Юніт-тести до лабораторної роботи № 6.2 (рекурсивний спосіб), варіант 8.
// Кучер Софія
// Запуск: відкрити цей файл у VS Code і натиснути F5 (або Ctrl+F5).

#define main lab_main          // беремо функції з лаби, але без її main()
#include "Lab_06_2_2.cpp"
#undef main

#include <sstream>
#include <string>
#include <cmath>

static int passed = 0, failed = 0;

#define CHECK_EQ(expected, actual)                                          \
    do {                                                                    \
        auto e_ = (expected);                                               \
        auto a_ = (actual);                                                 \
        if (e_ == a_) {                                                     \
            ++passed;                                                       \
        } else {                                                            \
            ++failed;                                                       \
            cout << "  FAIL line " << __LINE__ << ": " #actual              \
                 << " = " << a_ << ", expected " << e_ << endl;             \
        }                                                                   \
    } while (0)

#define CHECK_NEAR(expected, actual)                                        \
    do {                                                                    \
        double e_ = (expected), a_ = (actual);                              \
        if (fabs(e_ - a_) < 1e-9) {                                         \
            ++passed;                                                       \
        } else {                                                            \
            ++failed;                                                       \
            cout << "  FAIL line " << __LINE__ << ": " #actual              \
                 << " = " << a_ << ", expected " << e_ << endl;             \
        }                                                                   \
    } while (0)

#define CHECK(cond) CHECK_EQ(true, (bool)(cond))

static void RunTest(const char* name, void (*test)()) {
    int failedBefore = failed;
    test();
    cout << (failed == failedBefore ? "[ OK ] " : "[FAIL] ") << name << endl;
}

static void Summary() {
    cout << endl << "Checks passed: " << passed << ", failed: " << failed << endl;
    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
}

// ---------- Reverse ----------

void TestReverse_Odd() {
    int b[] = {1, 2, 3, 4, 5};
    Reverse(b, 0, 4);
    int e[] = {5, 4, 3, 2, 1};
    for (int i = 0; i < 5; i++) CHECK_EQ(e[i], b[i]);
}

void TestReverse_Even() {
    int b[] = {-7, 0, 12, 3, 9, -1};
    Reverse(b, 0, 5);
    int e[] = {-1, 9, 3, 12, 0, -7};
    for (int i = 0; i < 6; i++) CHECK_EQ(e[i], b[i]);
}

void TestReverse_OneElement() {
    int b[] = {42};
    Reverse(b, 0, 0);
    CHECK_EQ(42, b[0]);
}

void TestReverse_Twice() {
    int b[] = {4, -8, 15, 16, 23, 42, 0};
    int c[] = {4, -8, 15, 16, 23, 42, 0};
    Reverse(b, 0, 6);
    Reverse(b, 0, 6);
    for (int i = 0; i < 7; i++) CHECK_EQ(c[i], b[i]);
}

// ---------- Create ----------

void TestCreate_Range() {
    const int n = 100;
    int b[n];
    Create(b, n, -50, 50, 0);
    for (int i = 0; i < n; i++) CHECK(b[i] >= -50 && b[i] <= 50);
}

int main() {
    srand(1);
    RunTest("Reverse: odd number of elements", TestReverse_Odd);
    RunTest("Reverse: even number of elements", TestReverse_Even);
    RunTest("Reverse: one element", TestReverse_OneElement);
    RunTest("Reverse twice = original array", TestReverse_Twice);
    RunTest("Create: values in [Low, High]", TestCreate_Range);
    Summary();
    system("pause");
    return failed == 0 ? 0 : 1;
}
