

دلوقتي إحنا عاوزين نعمل generate للـ lookup tables اللي هنستخدمها في الـ Ziggurat algorithm علشان نقدر نولّد random numbers بتوزيع Gaussian.

الفكرة إننا هنقسم المساحة الموجودة تحت الـ probability density curve إلى مجموعة من الـ layers، وكل layer هتكون عبارة عن rectangle ليها نفس الـ area.

بدل ما نحسب إحداثيات الـ layers بإيدينا، هنكتب برنامج صغير يعمل الحسابات دي ويطبع لنا arrays جاهزة نستخدمها في الـ RNG implementation.

---

### نحدد الـ Limits والـ Layer Count

```
#define X_LIMIT  64.0
#define Y_LIMIT 1.0

#define RNG_LAYER_COUNT (1<<RNG_ZIGGURATE_LAYER_BITS)
#define RNG_SEARCH_ROUNDS (1<<RNG_SEARCH_ROUNDS_BITS)
```

هنا عندنا شوية constants:

- `X_LIMIT`: أقصى قيمة للـ X اللي هنبدأ منها.
    
- `Y_LIMIT`: أقصى قيمة للـ Y، وفي حالتنا هي 1.0.
    
- `RNG_LAYER_COUNT`: عدد الـ layers اللي عاوزين نعملها، ودي عبارة عن 2 مرفوعة للقوة `RNG_ZIGGURATE_LAYER_BITS`.
    
- `RNG_SEARCH_ROUNDS`: عدد مرات الـ search اللي هنستخدمها علشان نوصل لقيمة الـ area المناسبة.
    

خلي بالك إن `RNG_SEARCH_ROUNDS` مش عدد الـ layers، دي عدد مرات الـ binary search اللي هنعملها.

---

### نجهز الـ Arrays

```
double lay_xs_loc[RNG_LAYER_COUNT + 1] = {X_LIMIT};
double lay_ys_loc[RNG_LAYER_COUNT + 1] = {0.0};
```

إحنا محتاجين Array لكل من الـ X coordinates والـ Y coordinates الخاصة بالـ layers.

ليه حجم الـ arrays هو `RNG_LAYER_COUNT + 1` مش `RNG_LAYER_COUNT`؟

علشان إحنا محتاجين نخزن نقطة البداية ونقطة النهاية، وبالتالي لو عندنا N layers فهنحتاج N+1 points.

أول نقطة عندنا هي:

```
x[0] = X_LIMIT;
y[0] = 0.0;
```

يعني هنبدأ من النقطة `(64, 0)`.

ملحوظة: لما بنعمل initialization بالشكل ده:

```
double arr[5] = {64.0};
```

أول element بس اللي بياخد القيمة 64، وباقي الـ elements بتكون zero.

---

### فكرة الـ Equal Area

خلينا نفهم الأول إحنا عاوزين نحسب إيه.

إحنا عاوزين كل Rectangle من الـ layers يكون ليها نفس المساحة.

ومساحة الـ Rectangle بتساوي:

```
Area = Width * Height
```

وبالتالي:

```
Height = Area / Width
```

وده بالظبط اللي هنستخدمه في الكود.

بما إننا بنبدأ من النقطة:

```
(x[0], y[0]) = (64, 0)
```

هنحسب ارتفاع أول layer:

```
layer_height = area / lay_xs_loc[0];
```

وبعد كده نعرف الـ Y coordinate الجديدة:

```
final_height = lay_ys_loc[0] + layer_height;
```

يعني بشكل عام:

```
y[j+1] = y[j] + area / x[j]
```

بعد ما نحسب قيمة الـ Y الجديدة، محتاجين نعرف قيمة الـ X المقابلة ليها على الـ probability density curve.

وده اللي بتعمله الدالة:

```
x[j+1] = prob_dens_inv(y[j+1]);
```

بافتراض إن `prob_dens_inv(y)` بترجع قيمة الـ X المقابلة لمستوى الـ density اللي قيمته Y.

وبالتالي كل مرة بنحسب نقطة جديدة على الـ curve، ونستخدمها علشان نبدأ منها الـ layer اللي بعدها.

---

### نحدد الـ Area باستخدام Binary Search

```
double areaMin = 0.0;
double areaMax = X_LIMIT * Y_LIMIT;
```

دلوقتي إحنا لسه مش عارفين قيمة الـ area المناسبة لكل layer.

فهنستخدم Binary Search علشان نحدد القيمة دي.

هنبدأ بمدى:

```
areaMin = 0
areaMax = 64 * 1 = 64
```

وفي كل iteration هنجيب منتصف المدى:

```
double area = (areaMax + areaMin) * 0.5;
```

يعني:

```
area = (areaMin + areaMax) / 2
```

وبعدين نجرب القيمة دي ونشوف هل هتخلينا نقدر نرسم عدد الـ layers المطلوب ولا لأ.

---

### نبدأ الـ Search

```
for(size_t i = 0; i < RNG_SEARCH_ROUNDS; i++)
{
    lay_xs_loc[0] = X_LIMIT;
    lay_ys_loc[0] = 0.0;

    double area = (areaMax + areaMin) * 0.5;
    double final_height = 0.0;
```

الـ outer loop دي مسؤولة عن الـ Binary Search.

في كل iteration لازم نرجع لنقطة البداية:

```
lay_xs_loc[0] = X_LIMIT;
lay_ys_loc[0] = 0.0;
```

علشان إحنا كل مرة بنجرب قيمة `area` جديدة، فلازم نعيد حساب الـ layers من البداية.

وبعد كده نبدأ نحسب الـ layers واحدة واحدة باستخدام الـ inner loop.

---

### نحسب الـ Layers

```
for(size_t j = 0; j < RNG_LAYER_COUNT; j++)
{
    double layer_width = lay_xs_loc[j];

    double layer_height = area / layer_width;

    final_height = lay_ys_loc[j] + layer_height;

    if(final_height >= Y_LIMIT)
    {
        break;
    }

    lay_ys_loc[j+1] = final_height;
    lay_xs_loc[j+1] = prob_dens_inv(lay_ys_loc[j+1]);
}
```

خلينا نمشي واحدة واحدة.

**1. نجيب عرض الـ Layer الحالية**

```
double layer_width = lay_xs_loc[j];
```

الـ Width بتاع الـ Rectangle الحالية هو قيمة الـ X الموجودة في الـ index الحالي.

**2. نحسب ارتفاع الـ Layer**

```
double layer_height = area / layer_width;
```

إحنا عاوزين كل الـ rectangles يكون ليها نفس المساحة، فبنحسب الارتفاع من العلاقة:

```
Height = Area / Width
```

**3. نحسب الـ Y الجديدة**

```
final_height = lay_ys_loc[j] + layer_height;
```

إحنا مش بنبدأ من الصفر في كل layer، لكن بنبدأ من قيمة الـ Y اللي انتهت عندها الـ layer السابقة.

يعني:

```
y[j+1] = y[j] + layer_height
```

**4. نتأكد إننا لسه جوة الـ Y_LIMIT**

```
if(final_height >= Y_LIMIT)
{
    break;
}
```

هنا بنشوف هل الـ height الجديدة وصلت أو عدت الحد الأقصى بتاعنا ولا لأ.

لو وصلت لـ 1 أو عدتها، يبقى الـ area اللي بنجربها كبيرة ومش هتسمح لنا نكمل عدد الـ layers المطلوب داخل الحدود دي.

ساعتها بنخرج من الـ inner loop.

**5. نخزن النقطة الجديدة ونحسب الـ X المقابلة ليها**

```
lay_ys_loc[j+1] = final_height;

lay_xs_loc[j+1] = prob_dens_inv(lay_ys_loc[j+1]);
```

لو الـ Y الجديدة لسه أقل من `Y_LIMIT`، بنخزنها.

وبعد كده بنستخدم `prob_dens_inv()` علشان نجيب الـ X المقابلة ليها على الـ density curve.

وبكده نقدر نبدأ حساب الـ layer التالية.

---

### نحدث الـ Binary Search Bounds

بعد ما نخلص الـ inner loop، لازم نحدد هل قيمة الـ area اللي جربناها مناسبة ولا لأ.

```
if(final_height > Y_LIMIT)
{
    areaMax = area;
}
else
{
    areaMin = area;
}
```

هنا عندنا حالتين:

**الحالة الأولى:**

```
final_height > Y_LIMIT
```

معناها إن الـ area كبيرة، وبالتالي وصلنا للـ `Y_LIMIT` قبل ما نكمل عدد الـ layers المطلوب.

فلازم نقلل قيمة الـ area:

```
areaMax = area;
```

**الحالة التانية:**

```
final_height <= Y_LIMIT
```

معناها إننا قدرنا نكمل الـ layers المطلوبة من غير ما نتخطى الـ Y_LIMIT.

فممكن نجرب area أكبر:

```
areaMin = area;
```

وبكده في كل iteration بنقلل مساحة البحث للنصف تقريباً.

كل ما نزود عدد الـ search rounds، بنوصل لقيمة أدق للـ area المناسبة.

---

### نحدد آخر نقطة في الـ Arrays

```
lay_xs_loc[256] = 0.0;
lay_ys_loc[256] = 1.0;
```

هنا إحنا بنحدد آخر نقطة في الـ curve:

```
(x, y) = (0, 1)
```

ودي نقطة قمة الـ probability density curve في الشكل اللي بنستخدمه.

خلي بالك إن الـ index هنا مكتوب `256` بشكل مباشر.

الأفضل نستخدم:

```
lay_xs_loc[RNG_LAYER_COUNT] = 0.0;
lay_ys_loc[RNG_LAYER_COUNT] = 1.0;
```

علشان لو غيرنا عدد الـ layers، الكود يفضل شغال بشكل صحيح.

خصوصاً إننا من البداية عاملين حجم الـ arrays:

```
RNG_LAYER_COUNT + 1
```

---

### نطبع الـ Arrays

```
printf("const float lay_xs[]={\n");

for(size_t i = 0; i <= RNG_LAYER_COUNT; i++)
{
    printf("%a,\n", (float)lay_xs_loc[i]);
}

printf("};\n");
```

هنا بنطبع الـ X coordinates في صورة C array.

واستخدمنا:

```
%a
```

بدل `%f`.

الـ `%a` بتطبع الـ floating-point number في صورة hexadecimal representation.

وده مفيد جداً هنا لأننا بنولد أرقام ثابتة هنستخدمها بعد كده في الـ source code.

مثلاً ممكن تلاقي output بالشكل ده:

```
const float lay_xs[] = {
    0x1p+6,
    0x1.ec1894p+1,
    ...
};
```

والـ compiler يقدر يتعامل مع الـ hexadecimal floating-point literals دي بشكل مباشر.

لاحظ كمان إننا بنعمل cast إلى `float` قبل الطباعة:

```
(float)lay_xs_loc[i]
```

علشان القيم اللي هنستخدمها في الـ generated tables تكون بنفس precision بتاعة الـ `float` arrays اللي هنستخدمها في الـ RNG.

وبنكرر نفس الفكرة مع الـ Y coordinates:

```
printf("const float lay_ys[]={\n");

for(size_t i = 0; i <= RNG_LAYER_COUNT; i++)
{
    printf("%a,\n", (float)lay_ys_loc[i]);
}

printf("};\n");
```

وفي النهاية البرنامج بيطبع لنا جدولين:

- `lay_xs`: الـ X coordinates.
    
- `lay_ys`: الـ Y coordinates.
    

نقدر ناخد الـ output ونحطه في ملف `.c` ونستخدمه في الـ Ziggurat implementation.

---

### ملاحظات مهمة

**1. الفرق بين الـ Search والـ Layer Generation**

الـ outer loop مش بتعمل generate للـ layers النهائية مباشرة، لكنها بتجرب قيم مختلفة للـ area علشان تحدد القيمة المناسبة.

أما الـ inner loop فهي المسؤولة عن حساب إحداثيات الـ layers بناءً على الـ area الحالية.

**2. ليه بنستخدم Binary Search؟**

لأننا عاوزين نوصل لأكبر area تقريباً تخلينا نقدر نكمل عدد الـ layers المطلوب قبل الوصول إلى `Y_LIMIT`.

بدل ما نجرب قيم عشوائية أو نستخدم قيمة ثابتة، بنحدد المدى ونضيقه في كل iteration.

**3. خلي بالك من شرط الـ Break**

عندنا:

```
if(final_height >= Y_LIMIT)
```

لكن بعد الـ inner loop بنستخدم:

```
if(final_height > Y_LIMIT)
```

الأفضل نخلي منطق المقارنة متناسق؛ لأن حالة الوصول بالضبط إلى `Y_LIMIT` مختلفة عن حالة تخطيه، ولازم نحدد هل بنعتبر الوصول للحد نجاح ولا فشل حسب مكان الـ layer الحالية.

**4. آخر الـ Arrays**

الـ arrays اللي بنطبعها مبنية على الحسابات اللي حصلت في آخر search iteration، قبل تحديث الـ bounds في نفس الـ iteration.

وبالتالي هي تقريب للقيمة اللي وصل لها الـ Binary Search، مش إعادة حساب مستقلة باستخدام القيمة النهائية للـ bounds. لو عاوزين نضمن إن الجدول النهائي متوافق مع قيمة الـ area المختارة، نقدر نعمل generate للـ arrays مرة أخيرة بعد انتهاء الـ search.