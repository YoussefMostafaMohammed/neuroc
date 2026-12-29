

تخيل إننا عاوزين نعمل Matrix library بسيطة في C، نقدر من خلالها نعمل operations زي matrix addition و subtraction و multiplication، وكمان نقدر نعمل transpose للـ matrix.

أول حاجة لازم نفهمها إن الـ matrix مش لازم تكون متخزنة في memory كـ 2D array؛ إحنا ممكن نخزن كل العناصر في 1D array، ونستخدم شوية معلومات علشان نعرف نوصل لأي element باستخدام row و column.

---

## يعني إيه Matrix Descriptor؟

خلينا نفترض إن عندنا الـ matrix دي:

**A =**

| 1 | 2 | 3 |
| --- | --- | --- |
| 4 | 5 | 6 |

الـ matrix دي فيها 2 rows و 3 columns، لكن في الـ memory ممكن نخزنها بالشكل ده:

```c
float data[] = {1, 2, 3, 4, 5, 6};
```

يعني العناصر متخزنة ورا بعض في memory، وده اسمه **Row-major order**.

علشان نوصل للـ element اللي في row رقم `i` و column رقم `j`، بنحول الـ 2D index إلى 1D index:

`index(i,j) = i × cols + j`

مثلاً علشان نوصل لـ `A[1][2]`:

`index(1,2) = 1 × 3 + 2 = 5`

يعني بنوصل للـ element عن طريق `data[5]`، وقيمته 6.

بدل ما نفضل نستخدم `cols` في المعادلة، الـ implementation بتاعتنا بتستخدم مفهوم اسمه **Stride**.

### يعني إيه Stride؟

الـ stride هو عدد الـ elements اللي بنتحركها في الـ memory علشان نتحرك خطوة واحدة في اتجاه معين داخل الـ matrix.

عندنا نوعين:

- `rstr`: عدد الـ elements اللي بنتحركها لما ننزل row واحدة لتحت.
- `cstr`: عدد الـ elements اللي بنتحركها لما نتحرك column واحدة لليمين.

وبالتالي معادلة الوصول لأي element بتكون:

`index(i,j) = i × rstr + j × cstr`

في الـ normal row-major matrix:

```c
rstr = cols;
cstr = 1;
```

لأننا لما نتحرك column واحدة بنزود index بمقدار 1، ولما ننزل row بنعدي على كل عناصر الـ row، يعني بنزود index بمقدار `cols`.

---

## تعريف الـ Mat structure

من استخدامنا للـ `Mat` في الكود، الـ structure غالباً متعرفة بالشكل ده في `mat.h`:

```c
typedef struct {
    uint32_t rows;
    uint32_t cols;
    uint32_t rstr;
    uint32_t cstr;
    float *data;
} Mat;
```

كل member ليه وظيفة:

- `rows`: عدد الـ rows.
- `cols`: عدد الـ columns.
- `rstr`: الـ stride بتاع الـ rows.
- `cstr`: الـ stride بتاع الـ columns.
- `data`: pointer لأول element في الـ memory.

خلي بالك إن الـ `Mat` هنا مجرد **descriptor** بيوصف مكان وشكل الـ matrix، مش هو اللي بيعمل allocation للـ memory.

يعني لما نعمل:

```c
float data[6];
Mat A = mat_new(2, 3, data);
```

إحنا كدة بنخلي `A.data` يشاور على نفس الـ array اللي اسمها `data`، ومش بنحجز memory جديدة.

وده معناه إن مسؤولية الـ memory allocation والـ lifetime بتاعتها على الـ caller.

---

# Matrix Functions

## 1. mat_new

```c
Mat mat_new(uint32_t rows, uint32_t cols, float *data) {
    Mat m = {
        .rows = rows,
        .cols = cols,
        .rstr = cols,
        .cstr = 1,
        .data = data
    };

    return m;
}
```

الـ function دي بتعمل matrix descriptor جديد.

أول حاجة بنحدد عدد الـ rows والـ columns، وبعد كدة بنحدد الـ strides على أساس إن الـ matrix متخزنة بنظام row-major:

```c
.rstr = cols,
.cstr = 1,
```

وبنخلي `data` يشاور على الـ memory اللي الـ caller بعتها.

مثال:

```c
float data[] = {1, 2, 3, 4, 5, 6};
Mat A = mat_new(2, 3, data);
```

كدة الـ descriptor بتاع `A` هيكون:

```c
A.rows = 2;
A.cols = 3;
A.rstr = 3;
A.cstr = 1;
A.data = data;
```

ملحوظة: الـ function دي مش بتعمل allocation، ومش بتتأكد إن الـ pointer valid أو إن الـ array حجمها كفاية.

---

## 2. mat_set

```c
void mat_set(Mat dst, float val) {
    for (size_t i = 0; i < dst.rows * dst.cols; ++i) {
        dst.data[i] = val;
    }
}
```

الـ function دي بتخلي كل عناصر الـ matrix تساوي نفس القيمة `val`.

مثلاً:

```c
float data[6];
Mat A = mat_new(2, 3, data);

mat_set(A, 5.0f);
```

النتيجة:

**A =**

| 5 | 5 | 5 |
| --- | --- | --- |
| 5 | 5 | 5 |

هنا استخدمنا loop واحدة لأننا بنفترض إن الـ matrix متخزنة بشكل contiguous، يعني كل العناصر ورا بعض من غير gaps.

لكن خد بالك إن الـ implementation دي مش بتستخدم `rstr` و `cstr`، وبالتالي مش هتتعامل صح مع أي matrix view فيها strides مختلفة عن الـ normal row-major layout.

علشان نخليها تشتغل مع أي layout، نستخدم loop للـ rows و loop للـ columns:

```c
void mat_set(Mat dst, float val) {
    for (size_t i = 0; i < dst.rows; ++i) {
        for (size_t j = 0; j < dst.cols; ++j) {
            dst.data[i * dst.rstr + j * dst.cstr] = val;
        }
    }
}
```

---

## 3. mat_cpy

```c
void mat_cpy(Mat dst, Mat src) {
    assert(dst.rows >= src.rows);
    assert(dst.cols >= src.cols);

    for (size_t i = 0; i < src.rows; ++i) {
        for (size_t j = 0; j < src.cols; ++j) {
            dst.data[i * dst.cols + j] =
                src.data[i * src.cols + j];
        }
    }
}
```

الـ function دي بتنسخ محتويات matrix اسمها `src` إلى matrix تانية اسمها `dst`.

قبل ما نبدأ copy بنعمل checks:

```c
assert(dst.rows >= src.rows);
assert(dst.cols >= src.cols);
```

علشان نتأكد إن الـ destination حجمها يسمح إنها تستوعب الـ source.

ليه استخدمنا `>=` مش `==`؟

لأننا مش شرط ننسخ الـ matrix كلها على قد الـ destination. ممكن الـ destination تكون أكبر، والـ copy يحصل في الجزء اللي فوق على الشمال (top-left corner).

مثلاً لو عندنا:

**src =**

| 1 | 2 |
| --- | --- |
| 3 | 4 |

و:

**dst =**

| 0 | 0 | 0 |
| --- | --- | --- |
| 0 | 0 | 0 |
| 0 | 0 | 0 |

بعد `mat_cpy(dst, src)`:

**dst =**

| 1 | 2 | 0 |
| --- | --- | --- |
| 3 | 4 | 0 |
| 0 | 0 | 0 |

لاحظ إننا بنستخدم `dst.cols` في حساب index بتاع الـ destination، وبنستخدم `src.cols` في حساب index بتاع الـ source، لأن كل واحدة ممكن يكون عندها عدد columns مختلف.

لكن الـ implementation الحالية برضو بتفترض إن الاتنين contiguous وrow-major. النسخة اللي بتستخدم strides تكون:

```c
void mat_cpy(Mat dst, Mat src) {
    assert(dst.rows >= src.rows);
    assert(dst.cols >= src.cols);

    for (size_t i = 0; i < src.rows; ++i) {
        for (size_t j = 0; j < src.cols; ++j) {
            dst.data[i * dst.rstr + j * dst.cstr] =
                src.data[i * src.rstr + j * src.cstr];
        }
    }
}
```

`assert()` بتوقف البرنامج لو الشرط false، لكن لو الـ program اتعمله compile مع `NDEBUG` فالـ assertions بتكون disabled.

---

## 4. mat_transp

```c
Mat mat_transp(Mat m) {
    uint32_t rows = m.rows;
    m.rows = m.cols;
    m.cols = rows;

    uint32_t rstr = m.rstr;
    m.rstr = m.cstr;
    m.cstr = rstr;

    return m;
}
```

الـ function دي بتعمل transpose للـ matrix.

يعني لو عندنا:

**A =**

| 1 | 2 | 3 |
| --- | --- | --- |
| 4 | 5 | 6 |

فالـ transpose بتاعها:

**Aᵀ =**

| 1 | 4 |
| --- | --- |
| 2 | 5 |
| 3 | 6 |

أول حاجة بنبدل عدد الـ rows والـ columns:

```c
uint32_t rows = m.rows;
m.rows = m.cols;
m.cols = rows;
```

وبعد كدة بنبدل الـ strides:

```c
uint32_t rstr = m.rstr;
m.rstr = m.cstr;
m.cstr = rstr;
```

ليه بنبدل الـ strides كمان؟

لأن الاتجاهات اتعكست. اللي كان row بقى column، واللي كان column بقى row.

مثلاً في الـ matrix الأصلية:

```c
rstr = 3;
cstr = 1;
```

بعد الـ transpose:

```c
rstr = 1;
cstr = 3;
```

وبالتالي الـ indexing formula الجديدة:

`index(i,j) = i × 1 + j × 3`

هتخلينا نقرأ نفس الـ memory بترتيب الـ transpose.

### ملحوظة مهمة جداً

الـ function دي مش بتعمل transpose فعلي للعناصر في الـ memory، ومش بتعمل allocation أو copy لأي data.

هي بس بتغير الـ descriptor وترجعه تاني. وده اسمه **Transpose View**.

```c
Mat T = mat_transp(A);
```

دلوقتي `A` و `T` بيشاوروا على نفس الـ memory، لكن كل واحد بيوصفها بأبعاد وstrides مختلفة.

وده معناه إن:

- مفيش memory allocation جديدة.
- مفيش elements اتنقلت أو اتنسخت.
- العملية بتتم في `O(1)`.
- أي تعديل في element عن طريق `T` هيأثر على نفس الـ memory اللي `A` بتستخدمها.

---

## 5. mat_gen

```c
void mat_gen(Mat dst, float f(void)) {
    for (size_t i = 0; i < dst.rows * dst.cols; ++i) {
        dst.data[i] = f();
    }
}
```

الـ function دي بتملأ الـ matrix عن طريق function إحنا بنبعتها لها.

مثلاً ممكن نعمل function بتولد random float:

```c
float random_float(void) {
    return (float)rand() / (float)RAND_MAX;
}
```

وبعدين:

```c
mat_gen(A, random_float);
```

كل element في `A` هياخد نتيجة call جديدة للـ `random_float()`.

### نفهم الـ function parameter

```c
float f(void)
```

في parameter list بتاعة C، الـ function parameter بيتحول تلقائياً إلى function pointer. يعني تقدر تكتبها بشكل أوضح كدة:

```c
void mat_gen(Mat dst, float (*f)(void));
```

وده معناه إن `f` pointer على function:

- مش بتاخد arguments.
- بترجع `float`.

ولما نكتب:

```c
f();
```

إحنا بنعمل call للـ function اللي الـ pointer بيشاور عليها.

نفس الملاحظة هنا: الـ implementation الحالية بتتعامل مع الـ memory كأنها contiguous، ومش بتستخدم strides.

---

## 6. mat_fun

```c
void mat_fun(Mat dst, Mat src, float f(float)) {
    assert(dst.rows >= src.rows);
    assert(dst.cols >= src.cols);

    for (size_t i = 0; i < src.rows; ++i) {
        for (size_t j = 0; j < src.cols; ++j) {
            dst.data[i * dst.cols + j] =
                f(src.data[i * src.cols + j]);
        }
    }
}
```

الـ function دي بتطبق function معينة على كل element في الـ source matrix، وتحط النتيجة في الـ destination.

مثلاً لو عاوزين نعمل square لكل element:

```c
float square(float x) {
    return x * x;
}

mat_fun(B, A, square);
```

لو كانت `A`:

**A =**

| 1 | 2 |
| --- | --- |
| 3 | 4 |

فالنتيجة في `B` هتكون:

**B =**

| 1 | 4 |
| --- | --- |
| 9 | 16 |

الـ declaration دي:

```c
float f(float)
```

معناها function بتاخد `float` واحد وبترجع `float`، وهي في parameter list بتتحول إلى function pointer. وممكن نكتبها بشكل صريح:

```c
float (*f)(float)
```

ممكن كمان نمرر functions جاهزة زي `sqrtf` و `sinf` و `cosf`، أو أي function إحنا عاملينها بنفس الـ signature.

الـ assertions هنا بتسمح إن `dst` تكون أكبر من `src`، والـ result بيتكتب في الجزء العلوي الأيسر من `dst`.

وبرضو الـ implementation الحالية مش stride-aware.

---

## 7. mat_sub

```c
void mat_sub(Mat dst, Mat a, Mat b) {
    assert(dst.rows == a.rows);
    assert(dst.rows == b.rows);
    assert(dst.cols == a.cols);
    assert(dst.cols == b.cols);

    for (size_t i = 0; i < dst.rows; ++i) {
        for (size_t j = 0; j < dst.cols; ++j) {
            dst.data[i * dst.cols + j] =
                a.data[i * a.cols + j] -
                b.data[i * b.cols + j];
        }
    }
}
```

دي بتعمل matrix subtraction element by element.

يعني:

`C = A - B`

مثلاً:

**A =**

| 5 | 8 |
| --- | --- |
| 7 | 9 |

**B =**

| 1 | 3 |
| --- | --- |
| 2 | 4 |

يبقى:

**C =**

| 5-1 | 8-3 |
| --- | --- |
| 7-2 | 9-4 |

**=**

| 4 | 5 |
| --- | --- |
| 5 | 5 |

لازم الـ dimensions بتاعة الـ three matrices تكون متساوية؛ علشان كدة بنستخدم الـ assertions دي:

```c
assert(dst.rows == a.rows);
assert(dst.rows == b.rows);
assert(dst.cols == a.cols);
assert(dst.cols == b.cols);
```

والـ implementation الحالية بتستخدم `cols` في حساب الـ index، فبرضو مفترضة إن كل الـ matrices contiguous وrow-major.

---

## 8. mat_mul

```c
void mat_mul(Mat dst, Mat a, Mat b) {
    assert(dst.rows == a.rows);
    assert(dst.cols == b.cols);
    assert(a.cols == b.rows);

    memset(dst.data, 0, dst.rows * dst.cols * sizeof *dst.data);

    for (size_t i = 0; i < dst.rows; ++i) {
        for (size_t k = 0; k < a.cols; ++k) {
            for (size_t j = 0; j < dst.cols; ++j) {
                dst.data[i * dst.rstr + j * dst.cstr] +=
                    a.data[i * a.rstr + k * a.cstr] *
                    b.data[k * b.rstr + j * b.cstr];
            }
        }
    }
}
```

دي أهم function عندنا؛ لأنها بتنفذ **Matrix Multiplication**.

### الأول نفهم الـ dimensions

لو عندنا matrix `A` أبعادها `m x n`، وmatrix `B` أبعادها `n x p`، نقدر نضربهم في بعض، والـ result هتبقى أبعادها `m x p`:

`A_m× n × B_n× p = C_m× p`

لازم عدد الـ columns في `A` يساوي عدد الـ rows في `B`.

وده اللي بتتأكد منه الـ assertions:

```c
assert(dst.rows == a.rows);
assert(dst.cols == b.cols);
assert(a.cols == b.rows);
```

### نفهم الـ memset

```c
memset(dst.data, 0, dst.rows * dst.cols * sizeof *dst.data);
```

إحنا بنبدأ بتصفير الـ destination؛ لأن الـ multiplication عبارة عن accumulation، يعني كل element في `dst` هنجمع عليه كذا حاصل ضرب.

`memset()` بتاخد:

1. pointer لأول byte في الـ memory.
2. القيمة اللي هتكررها، وهنا `0`.
3. عدد الـ bytes اللي هتتكتب.

استخدمنا:

```c
sizeof *dst.data
```

بدل ما نكتب `sizeof(float)`؛ لأن `*dst.data` نوعه `float`، فالاتنين نفس الحجم، والطريقة دي بتخلي الكود مرتبط بنوع الـ pointed-to object.

خلي بالك إن `memset()` بتتعامل مع bytes، مش مع float elements. تصفير الـ float بالـ all-bits-zero شغال على الأنظمة الشائعة اللي بتستخدم IEEE-754، لكن الـ C standard مش بيضمن إن تمثيل `0.0f` لازم يكون كله zero bits في كل implementation. كمان السطر ده مفترض إن الـ destination contiguous.

لو عاوزين initialization تحترم الـ strides، نقدر نعمل:

```c
for (size_t i = 0; i < dst.rows; ++i) {
    for (size_t j = 0; j < dst.cols; ++j) {
        dst.data[i * dst.rstr + j * dst.cstr] = 0.0f;
    }
}
```

### نفهم الـ three loops

```c
for (size_t i = 0; i < dst.rows; ++i) {
    for (size_t k = 0; k < a.cols; ++k) {
        for (size_t j = 0; j < dst.cols; ++j) {
```

كل loop ليها معنى:

- `i`: بنحدد row في `A` والـ result `C`.
- `k`: بنمشي على columns بتاعة `A`، وهي نفسها rows بتاعة `B`.
- `j`: بنمشي على columns بتاعة `B` والـ result `C`.

معادلة ضرب المصفوفات هي:

`C_ij = Σ_k=0^n-1 A_ikB_kj`

يعني كل element في `C` بيتحسب من ضرب row من `A` في column من `B`، وبعد كدة بنجمع نواتج الضرب.

### مثال نمشي عليه

```c
A = {
    {1, 2, 3},
    {4, 5, 6}
};

B = {
    {7, 8},
    {9, 10},
    {11, 12}
};
```

أبعاد `A` هي `2 x 3`، وأبعاد `B` هي `3 x 2`، يبقى أبعاد `C` هتكون `2 x 2`.

أول element في الـ result:

`C_00 = A_00B_00 + A_01B_10 + A_02B_20`

`C_00 = 1×7 + 2×9 + 3×11 = 58`

والـ result بالكامل:

**C =**

| 58 | 64 |
| --- | --- |
| 139 | 154 |

### نفهم ترتيب الـ loops: i - k - j

ممكن تلاقي matrix multiplication مكتوبة بترتيب تاني:

```c
for (i)
    for (j)
        for (k)
```

لكن هنا إحنا مستخدمين:

```c
for (i)
    for (k)
        for (j)
```

الاتنين ممكن يطلعوا نفس النتيجة الرياضية، لكن ترتيب الـ loops بيأثر على الـ performance بسبب الـ CPU cache.

في الـ row-major layout، لما `j` تزيد إحنا بنتحرك على عناصر ورا بعض في نفس row من `B`، وكمان في نفس row من `dst`. وده بيساعد على الـ cache locality.

كمان قيمة `A[i][k]` بتتستخدم أكتر من مرة مع قيم `j` المختلفة، فإحنا بنستفيد من إعادة استخدامها.

### نفهم سطر الـ multiplication نفسه

```c
dst.data[i * dst.rstr + j * dst.cstr] +=
    a.data[i * a.rstr + k * a.cstr] *
    b.data[k * b.rstr + j * b.cstr];
```

نقسمه:

```c
dst.data[i * dst.rstr + j * dst.cstr]
```

ده الـ element اللي في `C[i][j]`.

```c
a.data[i * a.rstr + k * a.cstr]
```

ده الـ element اللي في `A[i][k]`.

```c
b.data[k * b.rstr + j * b.cstr]
```

ده الـ element اللي في `B[k][j]`.

يعني السطر كله بينفذ:

`C_ij += A_ik × B_kj`

والـ `k` loop هي اللي بتكرر العملية دي علشان تجمع كل الـ products المطلوبة.

### ليه mat_mul بتستخدم strides؟

لاحظ إن `mat_mul()` بتستخدم `rstr` و `cstr` في الوصول لعناصر `A` و `B` و `dst`.

وده معناه إن عملية الضرب نفسها تقدر تتعامل مع transposed views كـ inputs، من غير ما نعمل transpose فعلي للـ data.

لكن فيه مشكلة في initialization باستخدام `memset()`؛ لأنها بتفترض إن `dst` عبارة عن block متصل من الـ memory. علشان ندعم layouts مختلفة بشكل عام، الأفضل نصفر العناصر باستخدام loop والـ strides زي المثال اللي فوق.

كمان لازم `dst` ما تكونش بتتداخل في الـ memory مع `a` أو `b`؛ لأننا بنصفر `dst` قبل ما نبدأ الحساب، ولو نفس الـ memory مستخدمة كـ input ممكن البيانات الأصلية تتغير قبل ما نقرأها.

---

## 9. mat_print

```c
void mat_print(Mat m) {
    for (size_t i = 0; i < m.rows; ++i) {
        for (size_t j = 0; j < m.cols; ++j) {
            printf(" %6.2f", m.data[i * m.cols + j]);
        }
        printf("\n");
    }
}
```

الـ function دي بتطبع الـ matrix row by row.

الـ format specifier ده:

```c
%6.2f
```

معناه:

- `f`: اطبع floating-point number.
- `.2`: خلي فيه رقمين بعد العلامة العشرية.
- `6`: أقل عرض للـ field يكون 6 characters.

استخدمنا `printf("\n")` بعد كل row علشان نبدأ سطر جديد.

لكن فيه نفس المشكلة اللي قابلتنا في functions تانية: الـ indexing هنا بيعتمد على `m.cols`، فمش هيتعامل صح مع transposed view.

علشان نخليه stride-aware:

```c
void mat_print(Mat m) {
    for (size_t i = 0; i < m.rows; ++i) {
        for (size_t j = 0; j < m.cols; ++j) {
            printf(" %6.2f", m.data[i * m.rstr + j * m.cstr]);
        }
        printf("\n");
    }
}
```

---

# ملاحظات مهمة على الـ implementation

## 1. مش كل الـ functions بتستخدم Strides

إحنا ضفنا `rstr` و `cstr` علشان نقدر نمثل أكتر من memory layout، وخصوصاً الـ transpose view.

لكن مش كل الـ functions بتستخدمهم حالياً:

| Function | بتستخدم strides؟ |
|---|---|
| `mat_new` | بتحدد قيمهم للـ normal matrix |
| `mat_set` | لا |
| `mat_cpy` | لا |
| `mat_transp` | آه، بتبدلهم |
| `mat_gen` | لا |
| `mat_fun` | لا |
| `mat_sub` | لا |
| `mat_mul` | آه في الحساب، لكن `memset` مش stride-aware |
| `mat_print` | لا |

علشان كدة لو عاوزين الـ library كلها تدعم views بشكل consistent، لازم أي element access يستخدم المعادلة دي:

```c
data[i * rstr + j * cstr]
```

## 2. الـ Mat بيتبعت للـ functions by value

لما نكتب:

```c
void mat_set(Mat dst, float val)
```

إحنا بنبعت نسخة من الـ `Mat` structure نفسها للـ function، يعني الـ fields زي `rows` و `cols` بتتنسخ.

لكن الـ `data` pointer اللي جوة النسخة لسه بيشاور على نفس الـ array الأصلية.

علشان كدة لما نعمل:

```c
dst.data[i] = val;
```

إحنا بنعدل في الـ original array، حتى لو الـ descriptor نفسه اتبعت by value.

لكن لو غيرنا مثلاً:

```c
dst.rows = 10;
```

ده مش هيغير `rows` في الـ `Mat` الأصلية اللي عند الـ caller.

وده كمان بيوضح ليه `mat_transp()` بترجع `Mat` جديدة: هي بترجع descriptor معدّل، لكن بتفضل بتستخدم نفس الـ data.

## 3. خلي بالك من Integer Overflow

في تعبير زي:

```c
dst.rows * dst.cols
```

الـ multiplication ممكن يحصل بنوع `uint32_t` قبل ما النتيجة تتحول إلى `size_t`، وده ممكن يعمل overflow لو الأبعاد كبيرة.

الأفضل نعمل cast قبل الضرب:

```c
(size_t)dst.rows * dst.cols
```

ونفس الفكرة تنطبق على حساب حجم الـ memory بالـ bytes.

## 4. الـ assertions مش بديل عن التأكد من حجم الـ memory

الـ assertions الموجودة بتتأكد من توافق الـ dimensions، لكنها مش بتعرف إذا كان `data` فعلاً بيشاور على buffer حجمه كفاية ولا لأ.

وكمان لازم نفتكر إن `assert()` ممكن تتعطل لو `NDEBUG` متعرفة وقت الـ compilation.

## 5. الـ aliasing في mat_mul

يفضل إن الـ destination ما تشاركش نفس الـ memory مع أي input من inputs بتاعة `mat_mul()`.

السبب إننا بنصفر الـ destination قبل الـ multiplication. لو `dst` بتشير لنفس memory بتاعة `a` أو `b`، هنمسح input data قبل ما نستخدمها.

---

# الخلاصة

الـ `Mat` عندنا عبارة عن descriptor فيه dimensions وstrides وpointer للـ data.

أهم معادلة في الـ implementation كلها هي:

`index(i,j) = i × rstr + j × cstr`

لما تكون الـ matrix normal row-major:

```c
rstr = cols;
cstr = 1;
```

ولما نعمل transpose view بنبدل:

```c
rows <-> cols;
rstr <-> cstr;
```

من غير ما ننقل أي elements في الـ memory.

والحاجة المهمة اللي لازم ناخد بالنا منها إن أي function عاوزينها تشتغل مع كل الـ layouts لازم تستخدم الـ strides في كل element access، مش في جزء من الكود بس.
