تخيل إن عندنا المتغير ده:

```c
float f = 1.0f;
```

إحنا عارفين إن `f` بيخزن قيمة عشرية، ونقدر نطبعها عادي باستخدام `printf`:

```c
printf("f = %f\n", f);
```

بس في الحقيقة الكمبيوتر مش بيخزن الرقم بالشكل النصي `1.0`؛ هو بيخزنه على هيئة مجموعة من الـ bits.

طب إزاي نقدر نشوف الـ bits اللي متخزنة فعلياً جوة الـ `float`؟
وقبل ما نجاوب، محتاجين نفهم الفرق بين تخزين الـ integer وتخزين الـ floating-point numbers.

---

## 1. نراجع إزاي بنطبع Bits بتاعة Integer

خلينا نبدأ بـ `uint32_t`:

```c
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint32_t u = 1;

    printf("sizeof u = %zu bytes (%zu bits)\n",
           sizeof u, sizeof u * 8);

    for (size_t i = 0; i < 32; ++i)
    {
        size_t bit_idx = 31 - i;
        uint32_t bit = (u >> bit_idx) & 1u;
        printf("%u", (unsigned)bit);
    }

    printf("\n");
    return 0;
}
```

### نفهم الـ bit manipulation اللي بتحصل هنا

```c
uint32_t bit = (u >> bit_idx) & 1u;
```

إحنا بنستخدم عمليتين:

**أولاً: Right shift (`>>`)**

```c
u >> bit_idx
```

دي بتحرك الـ bits ناحية اليمين بعدد الخانات اللي موجود في `bit_idx`.

مثلاً لو:

```c
uint32_t u = 0b00000101;
```

وعملنا:

```c
u >> 2
```

النتيجة هتبقى:

```text
00000001
```

**ثانياً: Bitwise AND (`&`)**

```c
(u >> bit_idx) & 1u
```

بعد ما بنحرك الـ bit المطلوبة لحد أقصى اليمين، بنعمل AND مع `1` علشان نعزل آخر bit ونطلع قيمتها فقط.

يعني النتيجة هتكون `0` أو `1`.

### ليه بنكتب `31 - i`؟

إحنا عاوزين نطبع الـ bits من الـ Most Significant Bit (MSB) لحد الـ Least Significant Bit (LSB).

- الـ MSB في `uint32_t` هي bit رقم `31`.
- الـ LSB هي bit رقم `0`.

علشان كدة بنبدأ من `31` وننزل لحد `0`:

```c
size_t bit_idx = 31 - i;
```

ملحوظة: أرقام الـ bits هنا بتبدأ من صفر، مش من واحد.

---

## 2. طب ليه مش نعمل نفس الكلام مع Float؟

ممكن نفكر إننا نعمل الآتي:

```c
float f = 1.0f;

uint32_t bits = (f >> 1) & 1u; /* غلط */
```

لكن ده مش هيشتغل؛ لأن الـ bitwise shift operators زي `>>` و`<<` بتشتغل على أنواع integer، مش على `float`.

الـ `float` مش integer، وطريقة تمثيله مختلفة عن طريقة تمثيل `uint32_t`.

كمان خد بالك من الفرق بين العمليتين دول:

```c
uint32_t x = (uint32_t)f;
```

```c
/* إعادة تفسير الـ object representation، مش تحويل القيمة */
```

الـ cast العادي من `float` إلى `uint32_t` بيعمل **numeric conversion**؛ يعني بيحوّل القيمة العددية نفسها إلى integer.

مثلاً:

```c
float f = 4.75f;
uint32_t x = (uint32_t)f;
```

قيمة `x` هتبقى `4`؛ الجزء العشري بيتشال في التحويل ده.

إحنا مش عاوزين نحول القيمة من floating-point إلى integer. إحنا عاوزين نشوف نفس الـ bits اللي بتكوّن الـ `float`، ونعاملها كأنها integer علشان نقدر نستخدم bitwise operations عليها.

وده اسمه **type punning** أو إعادة تفسير الـ object representation.

---

## 3. إزاي Float بيتخزن؟ IEEE 754

أغلب الأنظمة الحديثة بتستخدم معيار اسمه **IEEE 754** لتمثيل الـ floating-point numbers.

في الـ common format اللي اسمه `binary32`، واللي غالباً بنقصده لما نقول 32-bit `float`، الـ 32 bits بيتقسموا إلى 3 أجزاء:

| الجزء | عدد الـ bits | وظيفته |
|---|---:|---|
| Sign | 1 bit | تحديد الإشارة: موجب أو سالب |
| Exponent | 8 bits | تحديد الـ power of 2 |
| Fraction (Significand field) | 23 bits | تحديد الجزء الكسري من الـ significand |

الشكل العام:

```text
 31            30                         23 22                         0
+---+--------------------------------------+----------------------------+
| S |             Exponent                 |          Fraction          |
+---+--------------------------------------+----------------------------+
  1 bit                 8 bits                         23 bits
```

يعني:

- bit رقم `31` هي الـ Sign bit.
- bits من `30` إلى `23` هي الـ Exponent.
- bits من `22` إلى `0` هي الـ Fraction.

لما نطبع الـ bits من الشمال لليمين، هنشوفها بالترتيب ده:

```text
S EEEEEEEE FFFFFFFFFFFFFFFFFFFFFFF
```

### 3.1 الـ Sign bit

الـ Sign bit بتحدد إشارة الرقم:

- `0` معناها positive.
- `1` معناها negative.

مثلاً `+1.0` و`-1.0` عندهم نفس الـ exponent ونفس الـ fraction، والاختلاف في الـ sign bit فقط، في تمثيل IEEE 754 المعتاد.

### 3.2 الـ Exponent

الـ Exponent بيحدد الرقم هيتضرب في أنهي power of 2.

لكن فيه نقطة مهمة: الـ exponent مش بيتخزن كـ signed integer عادي. في `binary32` بنستخدم طريقة اسمها **biased exponent**.

قيمة الـ bias في `binary32` هي `127`.

يعني:

```text
stored exponent = actual exponent + 127
actual exponent = stored exponent - 127
```

مثلاً لو الـ actual exponent هو `0`:

```text
stored exponent = 0 + 127 = 127
```

والعدد `127` بالـ binary على 8 bits هو:

```text
01111111
```

ولو الـ actual exponent هو `2`:

```text
stored exponent = 2 + 127 = 129
```

و`129` بالـ binary:

```text
10000001
```

### 3.3 الـ Fraction

الـ Fraction field بيخزن الـ bits اللي بتمثل الجزء بعد الـ leading `1` في الأرقام الطبيعية (normalized numbers).

يعني في حالة الأرقام الطبيعية، فيه `1` قبل الـ binary point مش محتاجين نخزنه؛ لأننا عارفين إنه موجود. وده اسمه **implicit leading 1** أو **hidden bit**.

علشان كدة الـ significand في الحالة الطبيعية بيكون:

```text
1.fraction
```

مش مجرد `fraction` لوحدها.

---

## 4. المعادلة اللي بنفك بيها Float

بالنسبة للـ normalized numbers في `binary32`:

```text
value = (-1)^sign × (1 + fraction) × 2^(exponent - 127)
```

هنا:

- `sign` هي قيمة الـ Sign bit، يا `0` يا `1`.
- `exponent` هو الرقم اللي متخزن في الـ 8 exponent bits بعد تحويلهم إلى decimal.
- `fraction` هي القيمة الكسرية اللي بتمثلها الـ 23 fraction bits.
- `127` هو الـ bias الخاص بـ `binary32`.

خلينا نطبّق الكلام ده على مثال `1.0f`.

---

## 5. نفهم تمثيل الرقم 1.0

أول حاجة نحول الرقم من decimal إلى binary:

```text
1.0 decimal = 1.0 binary
```

نكتب الرقم في الصورة العلمية الثنائية (binary scientific notation):

```text
1.0 = 1.0 × 2^0
```

إذن:

- Sign = `0` لأن الرقم موجب.
- Actual exponent = `0`.
- Stored exponent = `0 + 127 = 127`.
- Fraction = أصفار؛ لأن مفيش جزء بعد الـ `1`.

نحوّل الـ exponent إلى binary على 8 bits:

```text
127 = 01111111
```

إذن الـ 32 bits بتاعة `1.0f`:

```text
0 01111111 00000000000000000000000
```

وبالتالي:

| Field | Binary | Decimal / Meaning |
|---|---|---|
| Sign | `0` | Positive |
| Exponent | `01111111` | 127، والـ actual exponent = 127 - 127 = 0 |
| Fraction | `00000000000000000000000` | 0 |

نرجع للمعادلة:

```text
value = (-1)^0 × (1 + 0) × 2^0
      = 1 × 1 × 1
      = 1.0
```

وده يفسر ليه الـ bit pattern بتاع `1.0f` هو:

```text
00111111100000000000000000000000
```

وبالـ hexadecimal:

```text
0x3F800000
```

---

## 6. أمثلة على 2 و4 و8 و16 و32

خلينا نلاحظ إيه اللي بيتغير لما نضاعف الرقم كل مرة.

### 2.0

```text
2.0 = 1.0 × 2^1
```

- Sign = `0`.
- Actual exponent = `1`.
- Stored exponent = `1 + 127 = 128`.
- `128` بالـ binary = `10000000`.
- Fraction كلها أصفار.

```text
0 10000000 00000000000000000000000
```

Hex:

```text
0x40000000
```

### 4.0

```text
4.0 = 1.0 × 2^2
```

Stored exponent:

```text
2 + 127 = 129 = 10000001 (binary)
```

Bit pattern:

```text
0 10000001 00000000000000000000000
```

Hex:

```text
0x40800000
```

### 8.0 و16.0 و32.0

| Value | Actual exponent | Stored exponent | Exponent bits | 32-bit pattern (grouped) |
|---:|---:|---:|---|---|
| 8.0 | 3 | 130 | `10000010` | `0 10000010 00000000000000000000000` |
| 16.0 | 4 | 131 | `10000011` | `0 10000011 00000000000000000000000` |
| 32.0 | 5 | 132 | `10000100` | `0 10000100 00000000000000000000000` |

لاحظ إن الـ fraction فضلت كلها أصفار؛ لأن الأرقام دي powers of 2، وكل رقم منهم ممكن يتكتب بالشكل `1.0 × 2^n`.

---

## 7. نطلع الـ Bits باستخدام Pointer؟

ممكن تشوف كود بالشكل ده:

```c
float f = 1.0f;

float *fp = &f;
uint32_t *up = (uint32_t *)fp;

uint32_t u = *up;
```

الفكرة الظاهرية هنا إن `fp` و`up` بيشاوروا على نفس عنوان الذاكرة، لكن نوع المؤشر مختلف:

- `fp` بيقول للكمبايلر: المكان ده فيه `float`.
- `up` بيقول للكمبايلر: المكان ده فيه `uint32_t`.

وبالتالي إحنا بنحاول نقرأ نفس الـ memory representation على إنه `uint32_t`.

لكن **الطريقة دي مش آمنة في C**.

### ليه؟ Strict Aliasing Rule

في C فيه قواعد بتحدد إمتى ينفع نوصل لنفس الـ object باستخدام pointers من أنواع مختلفة.

بشكل عام، قراءة object من خلال pointer لنوع غير متوافق مع نوعه الأصلي ممكن تخالف الـ **strict aliasing rule**، وبالتالي ينتج عنها **undefined behavior**.

يعني ممكن الكود يشتغل معاك في build معين، وبعدها لما تستخدم optimization زي `-O3` تلاقي النتيجة اتغيرت أو الكود اتصرف بشكل غير متوقع.

وفيه كمان موضوع الـ alignment: مش مضمون إن أي عنوان مناسب لـ `float` يكون مناسب تلقائياً لـ `uint32_t` على كل الأنظمة.

ملحوظة مهمة: مجرد إن العنوانين اللي اتطبعوا متساويين مش معناه إن عملية القراءة من خلال `uint32_t *` أصبحت صحيحة حسب قواعد اللغة.

### كمان خلي بالك من الفرق بين الـ cast والـ pointer reinterpretation

```c
uint32_t u = (uint32_t)f;
```

ده بيحوّل **القيمة العددية**.

أما:

```c
uint32_t *up = (uint32_t *)&f;
u = *up;
```

فده بيحاول يقرأ **الـ object representation**، لكنه في الحالة دي معرض لمشكلة strict aliasing، فمش الحل اللي نعتمد عليه.

---

## 8. نستخدم Union

ممكن نعمل `union` فيها عضو من نوع `float` وعضو من نوع `uint32_t`:

```c
typedef union Bits
{
    float f;
    uint32_t u;
} Bits;
```

الـ `union` بتسمح لأعضائها بمشاركة نفس مساحة الذاكرة.

يعني `f` و`u` بيبدأوا من نفس المكان في الـ union، وحجم الـ union بيكون على الأقل كفاية لتخزين أكبر عضو فيها، مع مراعاة الـ alignment.

نقدر نكتب:

```c
float f = 1.0f;

Bits bits = {.f = f};
uint32_t u = bits.u;
```

هنا:

- `.f = f` دي designated initializer، معناها إننا بنهيّأ عضو `f` بقيمة المتغير `f`.
- بعد كدة بنقرأ العضو `u` علشان نشوف نفس الـ stored bytes على هيئة integer representation.

في C، قراءة عضو مختلف من الـ union بتُستخدم في type punning، لكن لازم تفضل واخد بالك إن تفسير الـ representation بيعتمد على تمثيل الأنواع في الـ implementation، وممكن تظهر مشكلة لو الـ bit pattern الناتج مش representation صالحة للنوع المقروء.

بالنسبة لهدفنا، وهو فحص تمثيل `float` على جهاز معروف إنه بيستخدم IEEE 754 binary32، الـ union طريقة شائعة ومباشرة.

لكن لو عاوز طريقة تتجنب مشاكل strict aliasing بشكل واضح ومناسب للكود portable أكتر، استخدم `memcpy` زي ما هنشوف بعد شوية.

---

## 9. الطريقة الآمنة باستخدام memcpy

نقدر ننسخ bytes من متغير `float` إلى متغير `uint32_t` باستخدام `memcpy`:

```c
#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main(void)
{
    float f = 1.0f;
    uint32_t bits;

    memcpy(&bits, &f, sizeof bits);

    printf("bits = 0x%08" PRIX32 "\n", bits);
    return 0;
}
```

المثال ده محتاج كمان:

```c
#include <inttypes.h>
```

علشان `PRIX32` macro اللي بنستخدمها مع `printf`.

`memcpy` بتنسخ bytes من مكان لمكان، ومش بتعمل type conversion، ومش بتخلي البرنامج يوصل للـ `float` عن طريق pointer غير متوافق.

**مهم:** لازم نتأكد إن `sizeof(float)` يساوي `sizeof(uint32_t)` قبل ما ننسخ حجم `uint32_t` من الـ float. وكمان تساوي الحجم لوحده مش كفاية علشان يضمن إن الـ `float` عندك IEEE 754 binary32؛ لازم نتأكد من خصائص الـ floating-point format كمان.

مثلاً على implementation بيستخدم binary32:

```c
_Static_assert(sizeof(float) == sizeof(uint32_t),
               "float and uint32_t must have the same size");
```

وممكن نراجع خصائص الـ float عن طريق `<float.h>`:

```c
#include <float.h>

#if FLT_RADIX != 2 || FLT_MANT_DIG != 24 || FLT_MAX_EXP != 128
#error This example requires an IEEE-754-like binary32 float format
#endif
```

الاختبار ده بيفحص خصائص أساسية للـ binary32، لكنه مش اختبار شامل لكل تفصيلة في الـ implementation.

---

## 10. نعمل Function تطبع الـ Float Bits

بدل ما نكرر نفس الـ loop كل مرة، نعمل function تستقبل `float` وتطبع الـ bits بتاعته.

```c
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>

#define ESC     "\033"
#define RESET   ESC "[0m"
#define FG_RED  ESC "[31m"
#define FG_YEL  ESC "[33m"
#define FG_CYAN ESC "[36m"

void float_print_bits(float f)
{
    uint32_t raw;
    memcpy(&raw, &f, sizeof raw);

    printf("f:%+16.12f --> ", f);

    for (size_t i = 0; i < 32; ++i)
    {
        if (i == 1 || i == 9)
        {
            printf(" ");
        }

        if (i == 0)
        {
            printf(FG_YEL);
        }
        else if (i < 9)
        {
            printf(FG_RED);
        }
        else
        {
            printf(FG_CYAN);
        }

        size_t bit_idx = 31 - i;
        unsigned bit = (unsigned)((raw >> bit_idx) & UINT32_C(1));
        printf("%u", bit);
    }

    printf(RESET "\n");
}
```

**ملحوظة:** المثال ده مفترض إن `float` عندك 32-bit وبتمثيل binary32. لو الـ `float` عندك مش كدة، مينفعش نفترض إن عدد الـ bits هو 32 أو إن تقسيم Sign/Exponent/Fraction هو نفسه.

### نفهم الـ loop

```c
for (size_t i = 0; i < 32; ++i)
```

هنلف 32 مرة؛ مرة لكل bit.

```c
size_t bit_idx = 31 - i;
```

بنبدأ من الـ MSB رقم 31 وننتهي عند الـ LSB رقم 0.

```c
uint32_t bit = (raw >> bit_idx) & 1u;
```

بنستخرج bit واحدة في كل iteration.

### ليه بنستخدم ألوان؟

إحنا عاوزين نميّز أجزاء الـ float عن بعضها:

- Sign bit باللون الأصفر.
- Exponent باللون الأحمر.
- Fraction باللون السماوي.

علشان كدة بنحدد اللون حسب قيمة `i`:

```c
if (i == 0)
    printf(FG_YEL);
else if (i < 9)
    printf(FG_RED);
else
    printf(FG_CYAN);
```

وبنحط مسافة بعد الـ Sign bit وبعد الـ Exponent علشان شكل الناتج يبقى:

```text
S EEEEEEEE FFFFFFFFFFFFFFFFFFFFFFF
```

### إيه هي ANSI escape sequences؟

دي sequences بتتبعت للـ terminal علشان تتحكم في طريقة عرض النص، زي تغيير اللون أو الرجوع للون الافتراضي.

مثلاً:

```c
#define FG_RED "\033[31m"
#define RESET  "\033[0m"
```

- `\033` هو Escape character.
- `[31m` معناها تغيير لون الكتابة للأحمر في terminal بيدعم ANSI colors.
- `[0m` معناها reset للـ text attributes.

في الكود الأصلي كان مكتوب:

```c
printf("RESET\n");
```

وده هيطبع كلمة `RESET` نفسها، مش هيشغّل الـ reset sequence.

الصحيح:

```c
printf(RESET "\n");
```

أو:

```c
printf("%s\n", RESET);
```

---

## 11. ليه بنكتب `f` بعد الرقم؟

في C، الـ floating-point literal اللي مكتوب من غير suffix بيكون نوعه `double` بشكل افتراضي:

```c
float a = 1.0;  /* 1.0 نوعه double، وبعدها يتحول إلى float */
```

أما:

```c
float b = 1.0f;
```

فالـ `f` suffix بتخلي الـ literal نفسه من نوع `float`.

ده مفيد لما نكون عاوزين نوضح إن القيمة المقصودة `float`، ونتجنب تحويل `double` إلى `float` وقت initialization.

خد بالك إن `printf` مع `%f` بيستقبل `double` في variadic arguments؛ لأن `float` بيتعمله promotion إلى `double` عند تمريره لدالة زي `printf`:

```c
printf("%f\n", b);
```

وده طبيعي وصحيح.

---

## 12. نفهم `sizeof` وعدد عناصر الـ Array

في الكود عندنا:

```c
float floats_list[] = {1.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f};
```

الكمبايلر بيحسب عدد العناصر تلقائياً من الـ initializer.

علشان نعرف عدد العناصر، ممكن نكتب:

```c
sizeof(floats_list) / sizeof(float)
```

- `sizeof(floats_list)` بترجع الحجم الكلي للـ array بالـ bytes.
- `sizeof(float)` بترجع حجم عنصر واحد بالـ bytes.
- القسمة بتدينا عدد العناصر.

والأكثر مرونة إننا نكتب:

```c
sizeof floats_list / sizeof floats_list[0]
```

كدة لو غيرنا نوع عناصر الـ array بعدين، مش هنحتاج نعدل نوع العنصر في حساب العدد.

```c
for (size_t i = 0;
     i < sizeof floats_list / sizeof floats_list[0];
     ++i)
{
    float_print_bits(floats_list[i]);
}
```

ملحوظة: الطريقة دي لحساب عدد العناصر بتشتغل والـ array لسه array في نفس الـ scope. لو array اتبعتت لدالة كـ parameter، فهي بتتحول عملياً إلى pointer، وساعتها `sizeof` للـ parameter هيرجع حجم الـ pointer مش حجم الـ array الأصلية.

---

## 13. نطلع Float من Bit Pattern جاهز

في الكود الأصلي كان عندنا:

```c
bits.u = 0b01000010100011001000000000000000;
float_print_bits(bits.f);
```

الفكرة إننا بنكتب الـ bits في عضو الـ integer داخل الـ union، وبعدها بنقرأ نفس الـ object representation من عضو الـ float.

ده مثال على type punning عن طريق union.

ممكن كمان نكتب نفس الـ pattern بالـ hexadecimal؛ وده غالباً أسهل في القراءة لأن كل رقم hexadecimal بيمثل 4 bits:

```text
0100 0010 1000 1100 1000 0000 0000 0000
  4    2    8    C    8    0    0    0
```

إذن:

```text
0b01000010100011001000000000000000
= 0x428C8000
```

### مثال: 70.25

الـ bit pattern:

```text
0 10000101 00011001000000000000000
```

وبالـ hexadecimal:

```text
0x428C8000
```

نفك الـ fields:

- Sign = `0`، إذن الرقم موجب.
- Exponent bits = `10000101` = 133.
- Actual exponent = 133 - 127 = 6.
- Fraction bits بتمثل `0.00011001` في binary.
- الـ significand = `1.00011001`.

إذن:

```text
value = 1.00011001₂ × 2^6
      = 1000110.01₂
      = 70.25₁₀
```

### مثال: 420

الـ bit pattern:

```text
0 10000111 10100100000000000000000
```

وبالـ hexadecimal:

```text
0x43D20000
```

- Sign = `0`.
- Stored exponent = 135.
- Actual exponent = 135 - 127 = 8.
- Significand = `1.101001` في binary.

إذن:

```text
1.101001₂ × 2^8 = 110100100₂ = 420₁₀
```

### ملاحظة مهمة على مثال 4.20 في الكود

الـ pattern المكتوب في الكود الأصلي:

```text
01000000100001101000000000000000
```

يساوي:

```text
0x40868000
```

وده بيمثل القيمة:

```text
4.203125
```

مش `4.20` بالضبط.

لو عاوز أقرب تمثيل binary32 للعدد العشري `4.2f`، فالـ bit pattern المعتاد هو:

```text
0x40866666
```

والقيمة المخزنة فعلياً تقريباً:

```text
4.19999980926513671875
```

وده مثال مهم على إن أرقام عشرية كتير مش بتتمثل بدقة كاملة في binary floating-point.

---

## 14. ليه بعض الأرقام العشرية مش بتتمثل بدقة في Float؟

خلينا نقارن بين decimal وbinary.

في النظام العشري، الرقم `0.5` سهل تمثيله:

```text
0.5
```

وفي binary:

```text
0.1₂
```

فهو بيتخزن بدقة في binary floating-point.

لكن `0.2` مثلاً مش ليه تمثيل binary منتهي؛ شبه فكرة إن `1/3` في decimal بيطلع:

```text
0.3333333333...
```

بنفس الفكرة، `0.2` في binary بيكون كسر دوري لا ينتهي:

```text
0.0011001100110011...
```

لكن الـ `float` عنده عدد محدود من الـ fraction bits، فبيخزن أقرب قيمة ممكنة.

علشان كدة ممكن تلاقي:

```c
float f = 4.2f;
printf("%.20f\n", f);
```

بيطبع قيمة قريبة من `4.2`، مش بالضرورة `4.20000000000000000000`.

**مهم:** ده مش bug في C ولا في الكمبيوتر؛ ده نتيجة طبيعية إننا بنمثل عدد كبير جداً من القيم باستخدام عدد محدود من الـ bits.

---

## 15. الحالات الخاصة في IEEE 754

لحد دلوقتي شرحنا الـ normalized numbers، اللي فيها الـ exponent field من `1` إلى `254` في binary32.

لكن فيه قيم خاصة لما الـ exponent field يكون كله أصفار أو كله آحاد.

### 15.1 Positive Zero وNegative Zero

لو:

```text
Exponent = 00000000
Fraction = 00000000000000000000000
```

فالنتيجة zero.

والـ sign bit ممكن تكون `0` أو `1`، وبالتالي فيه:

- `+0.0`
- `-0.0`

الاتنين بيتقارنوا متساويين باستخدام `==` في C، لكن تمثيلهم مختلف، وفي بعض العمليات ممكن يظهر فرق في السلوك.

### 15.2 Subnormal Numbers

لو الـ exponent كله أصفار، لكن الـ fraction مش كلها أصفار، فالعدد بيكون **subnormal** (أو denormal في تسمية أقدم).

في الحالة دي مفيش implicit leading `1`؛ الـ significand بيبدأ بـ `0`.

المعادلة في binary32:

```text
value = (-1)^sign × (fraction) × 2^(-126)
```

يعني الـ exponent الفعلي المستخدم هنا هو `1 - 127 = -126`، والـ significand بيكون `0.fraction` بدل `1.fraction`.

الـ subnormal numbers بتسمح بتمثيل أرقام صغيرة جداً بالقرب من الصفر، لكن بدقة أقل تدريجياً.

### 15.3 Infinity

لو:

```text
Exponent = 11111111
Fraction = 00000000000000000000000
```

فالنتيجة بتكون infinity:

- Sign = `0` → positive infinity.
- Sign = `1` → negative infinity.

### 15.4 NaN

لو الـ exponent كله آحاد والـ fraction مش كلها أصفار، القيمة بتكون `NaN`، اختصار **Not a Number**.

مثلاً ممكن يظهر في بعض العمليات غير الصالحة عددياً، زي:

```c
0.0f / 0.0f
```

خلي بالك إن مقارنة NaN بنفسه باستخدام `==` بترجع false:

```c
float x = 0.0f / 0.0f;
printf("%d\n", x == x); /* false في بيئة IEEE 754 */
```

وفي C نقدر نستخدم `isnan` من `<math.h>` علشان نختبره.

---

## 16. تصحيح شوية تفاصيل في الكود الأصلي

### 16.1 `printf("float to int u: %d\\n", u)`

في الكود الأصلي:

```c
printf("float to int u: %d\n", u);
```

المشكلة إن `u` نوعه `uint32_t`، لكن `%d` مخصص لـ `int`.

الأفضل تستخدم `<inttypes.h>` والـ format macro المناسب:

```c
#include <inttypes.h>

printf("u = %" PRIu32 "\n", u);
```

ولو عاوز تطبعه hexadecimal:

```c
printf("u = 0x%08" PRIX32 "\n", u);
```

### 16.2 `printf("%u", u_bit)`

الأفضل تخلي النوع اللي بتطبعه متوافق بشكل صريح مع `%u`:

```c
unsigned bit = (unsigned)((u >> bit_idx) & 1u);
printf("%u", bit);
```

### 16.3 طباعة الـ Pointer باستخدام `%p`

`%p` متوقع argument من نوع `void *`، فالأوضح تكتب:

```c
printf("fp = %p\n", (void *)fp);
```

لكن تذكّر إن طباعة العنوان مش معناها إن dereferencing المؤشر بنوع غير متوافق بقى صحيح.

### 16.4 `0b` في C

كتابة binary integer literal بالشكل ده:

```c
uint32_t x = 0b1010;
```

مدعومة في C23. إصدارات GCC الأقدم ممكن تقبلها كـ extension، لكن لو عاوز كود متوافق مع إصدارات C أقدم، استخدم hexadecimal أو decimal:

```c
uint32_t x = 0xA;
```

---

## 17. مثال كامل لتجربة الـ Float Bits

المثال الجاي بيستخدم `memcpy` لتفادي مشكلة strict aliasing، وبيطبع الـ Sign والـ Exponent والـ Fraction بألوان مختلفة.

```c
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <float.h>

#if FLT_RADIX != 2 || FLT_MANT_DIG != 24 || FLT_MAX_EXP != 128
#error This example requires a binary32-like float format
#endif

_Static_assert(sizeof(float) == sizeof(uint32_t),
               "This example requires 32-bit float storage");

#define ESC     "\033"
#define RESET   ESC "[0m"
#define FG_RED  ESC "[31m"
#define FG_YEL  ESC "[33m"
#define FG_CYAN ESC "[36m"

static void float_print_bits(float f)
{
    uint32_t raw;
    memcpy(&raw, &f, sizeof raw);

    printf("f:%+16.12f --> ", f);

    for (size_t i = 0; i < 32; ++i)
    {
        if (i == 1 || i == 9)
        {
            putchar(' ');
        }

        if (i == 0)
        {
            printf(FG_YEL);
        }
        else if (i < 9)
        {
            printf(FG_RED);
        }
        else
        {
            printf(FG_CYAN);
        }

        size_t bit_idx = 31 - i;
        unsigned bit = (unsigned)((raw >> bit_idx) & UINT32_C(1));
        printf("%u", bit);
    }

    printf(RESET "\n");
}

int main(void)
{
    printf("-------------------- float values --------------------\n");

    float floats_list[] = {1.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f};
    size_t count = sizeof floats_list / sizeof floats_list[0];

    for (size_t i = 0; i < count; ++i)
    {
        float_print_bits(floats_list[i]);
    }

    printf("\n-------------------- predefined bit patterns --------------------\n");

    uint32_t patterns[] = {
        UINT32_C(0x428C8000), /* 70.25f */
        UINT32_C(0x40866666), /* nearest binary32 representation of 4.2f */
        UINT32_C(0x43D20000)  /* 420.0f */
    };

    size_t pattern_count = sizeof patterns / sizeof patterns[0];

    for (size_t i = 0; i < pattern_count; ++i)
    {
        float value;
        memcpy(&value, &patterns[i], sizeof value);
        float_print_bits(value);
    }

    return 0;
}
```

**ملحوظة:** الـ `memcpy` هنا بتنسخ الـ representation بين `uint32_t` و`float`. المثال ما زال محتاج إن الـ implementation يستخدم الـ binary32 format وبنفس ترتيب الـ bytes المتوقع، وده اللي افترضناه في الشروط الموجودة فوق.

---

## 18. الخلاصة

- الـ `uint32_t` بيتعامل معاه كـ integer، فنقدر نستخدم عليه `>>` و`&` لاستخراج الـ bits.
- الـ `float` مش integer، وبالتالي مش بنعمل عليه bitwise operations مباشرة.
- تحويل `float` إلى `uint32_t` باستخدام cast بيحوّل القيمة العددية، مش بيكشف الـ bits.
- في IEEE 754 binary32، الـ 32 bits بتتقسم إلى Sign (1 bit)، Exponent (8 bits)، وFraction (23 bits).
- قيمة الـ exponent بتتخزن باستخدام bias قيمته `127`.
- في normalized numbers فيه implicit leading `1` في الـ significand.
- استخدام `uint32_t *` علشان تقرأ object من نوع `float` ممكن يخالف strict aliasing rules.
- الـ union ممكن تستخدم في type punning في C، لكن لازم تراعي خصائص الـ representation والـ implementation.
- `memcpy` طريقة واضحة لتفادي مشاكل aliasing عند نسخ الـ object representation.
- مش كل decimal fractions ليها تمثيل binary منتهي، وده سبب ظهور قيم تقريبية زي `4.2f`.
- الـ exponent field له حالات خاصة: zero، subnormal، infinity، وNaN.
