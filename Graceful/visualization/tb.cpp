#include "raylib.h"      // اضافه کردن توابع کتابخانه گرافیکی Raylib
#include <iostream>      // کتابخانه استاندارد ورودی و خروجی کنسول
#include <fstream>       // کتابخانه خواندن و نوشتن فایل‌ها
#include <sstream>       // کتابخانه جریان رشته‌ها (stringstream)
#include <string>        // کتابخانه کار با رشته‌ها
#include <vector>        // ساختار داده آرایه پویا (vector)
#include <map>           // جدول مپ برای شمارش فراوانی برچسب‌ها
#include <algorithm>     // الگوریتم‌های استاندارد

using namespace std;     // استفاده از فضای نام استاندارد

int main() {
    // --- گام اول: دریافت مقدار n و باز کردن فایل ---
    cout << "enter n: ";                       // دریافت عدد n از کاربر در ترمینال
    int n;                                     // متغیر n که بیانگر تعداد المان‌های u و v نیز هست
    if (!(cin >> n)) return 0;                 // بررسی دریافت ورودی معتبر

    string filename = to_string(n) + ".txt";   // ساخت نام فایل متناظر بر اساس n (مثلاً 3.txt)[cite: 1]
    ifstream file(filename);                   // باز کردن فایل متنی
    if (!file.is_open()) {                     // بررسی وجود یا در دسترس بودن فایل
        cerr << "Error: Could not open file " << filename << endl;
        return 1;
    }

    // --- ساختارهای داده‌ای درخواستی ---
    vector<int> A;                             // آرایه A که A[i] اولین عدد answer شماره i است
    vector<vector<int>> u;                     // آرایه دوبعدی u که u[i] شامل n عدد بعدی answer شماره i است
    vector<vector<int>> v;                     // آرایه دوبعدی v که v[i] شامل n عدد بعدی answer شماره i است
    vector<int> B;                             // آرایه B که B[i] آخرین عدد answer شماره i است

    map<int, int> freq;                        // ذخیره فراوانی کل اعداد برای رسم نمودار
    int maxLabel = 0;                          // نگهداری بیشترین مقدار برچسب دیده شده

    // --- گام دوم: پارس کردن پاسخ‌ها بر اساس ساختار درخواستی ---
    string line;                               // نگهداری متن هر سطر
    bool inAnswerBlock = false;                // پرچم ورود به بخش answer
    vector<int> currentAnswerNumbers;          // نگهداری موقت تمام اعداد یک بلاک answer

    while (getline(file, line)) {              // خواندن خط به خط فایل
        // حذف فاصله‌ها و کاراکترهای مخفی انتهای خط
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
            line.pop_back();
        }

        // بررسی شروع یک answer جدید یا رسیدن به انتهای فایل[cite: 1]
        bool isAnswerHeader = (line.find("answer") != string::npos && line.find("---") != string::npos);[cite: 1]
        bool isFoundFooter = (line.find("found") != string::npos);[cite: 1]

        if (isAnswerHeader || isFoundFooter) {
            // اگر قبلاً در یک بلاک بودیم و اعداد آن جمع‌آوری شده‌اند، آنها را به آرایه‌ها منتقل می‌کنیم
            if (inAnswerBlock && !currentAnswerNumbers.empty()) {
                // طبق ساختار، کل اعداد یک پاسخ باید برابر با 1 + n + n + 1 یعنی 2*n + 2 باشد
                if ((int)currentAnswerNumbers.size() >= 2 * n + 2) {
                    // ۱. اولین عدد وارد A[i] می‌شود
                    A.push_back(currentAnswerNumbers[0]);

                    // ۲. n عدد بعدی وارد سطر جدید آرایه دوبعدی u می‌شوند
                    vector<int> current_u;
                    for (int j = 1; j <= n; ++j) {
                        current_u.push_back(currentAnswerNumbers[j]);
                    }
                    u.push_back(current_u);

                    // ۳. n عدد بعدی وارد سطر جدید آرایه دوبعدی v می‌شوند
                    vector<int> current_v;
                    for (int j = n + 1; j <= 2 * n; ++j) {
                        current_v.push_back(currentAnswerNumbers[j]);
                    }
                    v.push_back(current_v);

                    // ۴. آخرین عدد وارد B[i] می‌شود
                    B.push_back(currentAnswerNumbers[2 * n + 1]);
                }
                currentAnswerNumbers.clear();   // پاکسازی بافر موقت برای خواندن جواب بعدی
            }

            if (isFoundFooter) {               // رسیدن به خط پایانی گزارش تعداد جواب‌ها[cite: 1]
                inAnswerBlock = false;
                break;
            }

            inAnswerBlock = true;              // شروع یک answer جدید
            continue;
        }

        // خواندن اعداد سطرهای داخل بلاک فعلی
        if (inAnswerBlock) {
            stringstream ss(line);
            int val;
            while (ss >> val) {
                if (val >= 0) {                // فیلتر مقادیر منفی (در صورت وجود)[cite: 1]
                    currentAnswerNumbers.push_back(val);
                    freq[val]++;               // افزایش شمارنده فراوانی برای نمودار
                    if (val > maxLabel) {
                        maxLabel = val;
                    }
                }
            }
        }
    }
    file.close();                              // بستن فایل

    int totalAnswers = (int)A.size();          // تعداد پاسخ‌های تفکیک‌شده
    cout << "Successfully parsed " << totalAnswers << " answers." << endl;
    cout << "Max label found: " << maxLabel << endl;

    // --- گام سوم: آماده‌سازی داده‌های رسم نمودار ---
    vector<int> labels;                        // لیست شماره لیبل‌ها
    vector<int> counts;                        // فراوانی متناظر با هر لیبل
    int maxFreq = 0;

    for (int i = 0; i <= maxLabel; ++i) {
        labels.push_back(i);
        int c = freq[i];
        counts.push_back(c);
        if (c > maxFreq) maxFreq = c;
    }

    if (maxFreq == 0) maxFreq = 10;
    int yAxisMax = ((maxFreq + 19) / 20) * 20; // گرد کردن سقف محور Y برای تقسیم‌بندی منظم‌تر

    // --- گام چهارم: راه‌اندازی و رسم پنجره Raylib ---
    const int screenWidth = 1100;
    const int screenHeight = 650;
    InitWindow(screenWidth, screenHeight, "Label Frequency Across Labelings");
    SetTargetFPS(60);

    const float padLeft = 80.0f;
    const float padRight = 50.0f;
    const float padTop = 60.0f;
    const float padBottom = 70.0f;

    const float plotWidth = screenWidth - padLeft - padRight;
    const float plotHeight = screenHeight - padTop - padBottom;

    Color gridColor = { 220, 220, 225, 255 };  // رنگ خطوط شبکه
    Color axisColor = { 100, 100, 100, 255 };  // رنگ کادر نمودار
    Color lineColor = { 30, 90, 180, 255 };    // رنگ خط اتصال
    Color pointColor = { 15, 60, 140, 255 };   // رنگ نقاط

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // عنوان نمودار
        string title = "Label Frequency Across Graceful Labelings - P(" + to_string(n) + ")";
        int titleWidth = MeasureText(title.c_str(), 18);
        DrawText(title.c_str(), (screenWidth - titleWidth) / 2, 20, 18, DARKGRAY);

        // رسم خطوط گرید عمودی و برچسب‌های محور افقی (X)
        for (size_t i = 0; i < labels.size(); ++i) {
            float x = padLeft + (float)i / (labels.size() > 1 ? (labels.size() - 1) : 1) * plotWidth;
            DrawLineV({ x, padTop }, { x, padTop + plotHeight }, gridColor);

            string lbl = to_string(labels[i]);
            int tw = MeasureText(lbl.c_str(), 11);
            DrawText(lbl.c_str(), (int)(x - tw / 2.0f), (int)(padTop + plotHeight + 8), 11, DARKGRAY);
        }

        // رسم خطوط گرید افقی و مقادیر محور عمودی (Y)
        int yDivisions = 6;
        for (int i = 0; i <= yDivisions; ++i) {
            float yVal = (float)i / yDivisions * yAxisMax;
            float y = (padTop + plotHeight) - ((float)i / yDivisions) * plotHeight;
            DrawLineV({ padLeft, y }, { padLeft + plotWidth, y }, gridColor);

            string yStr = to_string((int)yVal);
            int tw = MeasureText(yStr.c_str(), 12);
            DrawText(yStr.c_str(), (int)(padLeft - tw - 10), (int)(y - 6), 12, DARKGRAY);
        }

        // کادر دور نمودار
        DrawRectangleLines((int)padLeft, (int)padTop, (int)plotWidth, (int)plotHeight, axisColor);

        // نام محورها
        const char* xLabel = "Label (x)";
        DrawText(xLabel, (int)(padLeft + plotWidth / 2 - MeasureText(xLabel, 14) / 2), (int)(padTop + plotHeight + 35), 14, BLACK);

        const char* yLabel = "Frequency";
        DrawText(yLabel, 15, (int)(padTop + plotHeight / 2 - 10), 14, BLACK);

        // مختصات نقاط روی نمودار
        vector<Vector2> points;
        for (size_t i = 0; i < labels.size(); ++i) {
            float px = padLeft + (float)i / (labels.size() > 1 ? (labels.size() - 1) : 1) * plotWidth;
            float py = (padTop + plotHeight) - ((float)counts[i] / yAxisMax) * plotHeight;
            points.push_back({ px, py });
        }

        // رسم خطوط اتصال
        for (size_t i = 0; i + 1 < points.size(); ++i) {
            DrawLineEx(points[i], points[i + 1], 2.2f, lineColor);
        }

        // رسم نقاط داده و جعبه Hover
        Vector2 mousePos = GetMousePosition();
        int hoveredIdx = -1;

        for (size_t i = 0; i < points.size(); ++i) {
            DrawCircleV(points[i], 3.5f, pointColor);
            if (CheckCollisionPointCircle(mousePos, points[i], 8.0f)) {
                hoveredIdx = (int)i;
            }
        }

        if (hoveredIdx != -1) {
            DrawCircleV(points[hoveredIdx], 6.0f, RED);
            string tip = "Label " + to_string(labels[hoveredIdx]) + ": " + to_string(counts[hoveredIdx]);
            int tipWidth = MeasureText(tip.c_str(), 14);
            DrawRectangle((int)mousePos.x + 10, (int)mousePos.y - 30, tipWidth + 16, 26, Fade(BLACK, 0.8f));
            DrawText(tip.c_str(), (int)mousePos.x + 18, (int)mousePos.y - 24, 14, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}