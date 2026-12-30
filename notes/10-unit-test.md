# Testing Matrix Multiplication

لحد دلوقتي إحنا عملنا implementation للـ matrix multiplication، بس محتاجين نتأكد إن الـ implementation بتاعتنا شغالة صح، وده عن طريق إننا نعمل شوية tests للحالات المختلفة.

بدل ما كل مرة نكتب matrices جوة `main.c` ونجرب الـ multiplication بشكل يدوي، هنعمل directory اسمها `test` ونحط فيها test files منفصلة عن الـ source code بتاع المشروع.

---

### نعمل أول Test

هنعمل file اسمه `test_mat_mul.c` جوة `test` directory.

```
#include <assert.h>
#include "helpers.h"

void test_mat_mul_square(void){
  Mat a={.rows=2,.cols=2,.data=(float[]){1.0f,2.0f,3.0f,4.0f}};
  Mat b={.rows=2,.cols=2,.data=(float[]){4.0f,3.0f,2.0f,1.0f}};
  Mat expected={.rows=2,.cols=2,.data=(float[]){8.0f,5.0f,20.0f,13.0f}};
  Mat result={.rows=2,.cols=2,.data=(float[4]){0.0f}};

  mat_mul(result,a,b);

  assert(mat_eq(result,expected));
}

int main(void){
  test_mat_mul_square();
  return 0;
}
```

خلينا نفهم عملنا إيه:

- `a` و `b` هما الـ input matrices.
    
- `expected` هي الـ matrix اللي المفروض تطلع من عملية الـ multiplication.
    
- `result` هي الـ matrix اللي هنخزن فيها نتيجة الـ multiplication.
    

لاحظ إننا استخدمنا:

```
.data=(float[]){1.0f,2.0f,3.0f,4.0f}
```

وده اسمه **Compound Literal** في C، وبيسمح لنا نعمل unnamed array ونستخدم الـ pointer بتاعها مباشرة في الـ struct initializer.

وبرضو استخدمنا:

```
.data=(float[4]){0.0f}
```

هنا بنعمل array حجمها 4 وكل عناصرها بتبدأ بصفر، لأن باقي العناصر اللي ملهاش initializer بتتعملها zero initialization.

**ملحوظة:** الـ expected matrix لازم تكون محسوبة صح.

في المثال بتاعنا:

Matrix A:

```
1  2
3  4
```

Matrix B:

```
4  3
2  1
```

إذن:

```
Result = A * B

      | 1*4 + 2*2    1*3 + 2*1 |
      | 3*4 + 4*2    3*3 + 4*1 |

      |  8    5 |
      | 20   13 |
```

لاحظ إن أول عنصر في الـ expected matrix هو `8.0f` مش `2.0f`.

---

### نعمل Test لحالة مختلفة

مش كفاية نختبر multiplication بين ماتريكسين مربعتين، محتاجين نختبر كمان حالة إن الـ matrices تكون بأبعاد مختلفة.

هنستخدم هنا:

- Matrix أبعادها `3x1`.
    
- Matrix أبعادها `1x4`.
    
- والنتيجة المفروض تكون `3x4`.
    

```
void test_mat_mul_vec(void){
  Mat a={.rows=3,.cols=1,.data=(float[]){3.0f,2.0f,1.0f}};
  Mat b={.rows=1,.cols=4,.data=(float[]){1.0f,2.0f,3.0f,4.0f}};

  Mat expected={
    .rows=3,
    .cols=4,
    .data=(float[]){3,6,9,12,2,4,6,8,1,2,3,4}
  };

  Mat result={.rows=3,.cols=4,.data=(float[12]){0.0f}};

  mat_mul(result,a,b);

  assert(mat_eq(result,expected));
}
```

الـ multiplication هنا عبارة عن Outer Product.

Matrix A:

```
3
2
1
```

Matrix B:

```
1  2  3  4
```

النتيجة:

```
3*1  3*2  3*3  3*4
2*1  2*2  2*3  2*4
1*1  1*2  1*3  1*4
```

يعني:

```
| 3  6  9  12 |
| 2  4  6   8 |
| 1  2  3   4 |
```

لاحظ إننا استخدمنا `float[12]` للـ result لأن عدد العناصر في الماتريكس الناتجة هو:

```
3 * 4 = 12
```

---

### نعمل Helper Function للمقارنة

بدل ما نكرر كود مقارنة الـ matrices في كل test، عملنا function اسمها `mat_eq` وحطيناها في file اسمه `helpers.h`.

```
static inline bool mat_eq(Mat result,Mat expected){
  if(expected.rows!=result.rows) {
    printf("Rows mismatch (Result: %zu != Expected: %zu)\n",
           result.rows,expected.rows);
    return false;
  }

  if(expected.cols!=result.cols) {
    printf("Cols mismatch (Result: %zu != Expected: %zu)\n",
           result.cols,expected.cols);
    return false;
  }

  for(size_t idx=0; idx<result.rows*result.cols; idx++){
    if(result.data[idx]!=expected.data[idx])
    {
      printf("Result:\n");
      mat_print(result);

      printf("Expected:\n");
      mat_print(expected);

      printf("Data mismatch @%zu (Result: %f != Expected: %f)\n",
             idx,result.data[idx],expected.data[idx]);

      return false;
    }
  }

  return true;
}
```

الـ function بتعمل الآتي:

1. بتتأكد إن عدد الـ rows في الماتريكسين متساوي.
    
2. بتتأكد إن عدد الـ columns متساوي.
    
3. بتعمل loop على كل العناصر وتقارن بينها.
    
4. لو لقت اختلاف بتطبع الـ result والـ expected ومكان الاختلاف.
    
5. لو كل العناصر متساوية بترجع `true`.
    

لاحظ إننا استخدمنا:

```
static inline bool mat_eq(...)
```

- `static`: علشان الـ function تكون متاحة داخل الـ translation unit اللي بيعمل include للـ header فقط.
    
- `inline`: بتسمح للـ compiler إنه يعمل inline expansion للـ function، وده مش معناه إنه ملزم يعمل كده.
    
- `bool`: علشان الـ function بترجع إما `true` أو `false`.
    

وكمان عملنا header guard للـ `helpers.h`:

```
#ifndef TEST_HELPER_H_
#define TEST_HELPER_H_

// helpers

#endif
```

علشان نمنع إن محتويات الـ header تتعملها inclusion أكتر من مرة في نفس الـ translation unit.

---

### إزاي نعمل Assertions؟

استخدمنا standard library header اسمه:

```
#include <assert.h>
```

وبعد كده:

```
assert(mat_eq(result,expected));
```

الـ `assert` بتاخد expression:

- لو الـ expression رجعت `true` البرنامج بيكمل عادي.
    
- لو رجعت `false` بتطبع رسالة فيها مكان الـ assertion الفاشل وبتعمل `abort()` للبرنامج.
    

وده مفيد جداً في الـ testing لأننا مش محتاجين نكتب if/else في كل test علشان نتحقق من النتيجة.

ملحوظة: لو عملنا compile باستخدام `-DNDEBUG`، الـ assertions بتتعطل، فلازم ناخد بالنا من ده في build الخاص بالـ tests.

---

### نربط الـ Tests بالـ Makefile

دلوقتي محتاجين نخلي الـ Makefile يكتشف الـ test files الموجودة في `test` directory ويعملها build تلقائياً.

```
TEST_SRCS=$(wildcard $(TEST)/*.c)

TEST_BINS=$(patsubst $(TEST)/%.c,$(BIN)/$(TEST)/%,$(TEST_SRCS))
```

- `TEST_SRCS`: بتجيب كل ملفات `.c` الموجودة في `test`.
    
- `TEST_BINS`: بتحول أسماء الـ source files لأسماء الـ executables اللي هتتعمل جوة `bin/test`.
    

بعد كده عملنا rule للـ test binaries:

```
$(BIN)/$(TEST)/%: $(TEST)/%.c $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $^ -o $@
```

خلينا نفهم الـ automatic variables:

- `$@`: اسم الـ target، يعني الـ executable اللي هيتعمل.
    
- `$^`: كل الـ prerequisites، يعني test source file بالإضافة للـ library object files.
    
- `$(@D)`: الـ directory اللي موجود فيه الـ target.
    

استخدمنا `mkdir -p $(@D)` علشان نضمن إن الـ directory موجود قبل ما نعمل build.

لاحظ إننا بنعمل link للـ test مع `LIB_OBJS` علشان نقدر نستخدم functions الموجودة في المشروع، زي `mat_mul` و `mat_print`.

وبعدها عملنا:

```
test: $(TEST_BINS)
	@$(TEST)/run_tests.sh $^
```

كده لما نكتب:

```
make test
```

Make هتعمل build لكل الـ test executables الأول، وبعد كده تشغلهم عن طريق `run_tests.sh`.

---

### نعمل Test Runner

بدل ما نشغل كل test executable بنفسنا، عملنا script اسمه `run_tests.sh`.

```
for test in $@
do
    printf "%-15s " $(basename "$test")

    if output=$($test 2>&1)
    then
        print_grn "--> PASS!\n"
    else
        print_red "--> FAIL!\n"
        echo "$output"
        exit 1
    fi
done

print_grn "\nALL TEST PASSED!\n"
```

الـ script بتاخد أسماء الـ test executables عن طريق `$@` وبتعمل loop عليهم.

في كل مرة:

- بتشغل البرنامج.
    
- لو البرنامج رجع exit status يساوي صفر، بتطبع PASS.
    
- لو رجع non-zero، بتطبع FAIL وتعرض الـ output.
    

لاحظ إن:

```
output=$($test 2>&1)
```

دي اسمها Command Substitution.

بتشغل البرنامج وبتحفظ الـ output بتاعه في variable اسمها `output`.

واستخدمنا `2>&1` علشان ندمج `stderr` مع `stdout` ونقدر نلتقط الاتنين مع بعض.

**ملحوظة مهمة:** لازم نستخدم `exit 1` عند فشل أي test، مش `exit 0`، لأن `exit 0` معناه إن الـ script انتهى بنجاح حتى لو الاختبار فشل.

---

### مشكلة ظهرت أثناء الـ Debugging

لما شغلنا:

```
make test
```

ظهر عندنا:

```
test_dummy      --> PASS!
test_mat_mul    --> FAIL!
test_mat_mul: test/test_mat_mul.c:10:
test_mat_mul_square: Assertion `mat_eq(result,expected)' failed.
```

لاحظنا إن الـ assertion فشل، لكن الـ `printf` statements الموجودة جوة `mat_eq` مش ظاهرة.

إيه السبب؟

المشكلة كانت في طريقة تشغيل الـ test داخل الـ runner:

```
output=$($test 2>&1)
```

لأننا بنعمل capture للـ output عن طريق Command Substitution، فالـ `stdout` هنا بيكون fully buffered بدل ما يكون line-buffered لما يكون متوصل مباشرة بالـ terminal.

ولما يحصل `abort()` بسبب فشل الـ assertion، الـ buffered output ممكن ميتمش flush ليه.

الحل إننا نعمل:

```
fflush(stdout);
```

بعد الـ diagnostic messages وقبل ما نرجع `false`.

مثلاً:

```
printf("Data mismatch @%zu (Result: %f != Expected: %f)\n",
       idx,result.data[idx],expected.data[idx]);

fflush(stdout);

return false;
```

كده بنتأكد إن الـ output يتكتب قبل ما الـ assertion تعمل abort.

وفي نفس الوقت اكتشفنا إن قيمة أول عنصر في الـ expected matrix كانت مكتوبة غلط؛ المفروض تكون `8.0f` مش `2.0f` حسب عملية الضرب الحسابية.

---

### ملحوظة بخصوص مقارنة الـ Floating Point

إحنا حالياً بنقارن عناصر الماتريكس باستخدام:

```
result.data[idx] != expected.data[idx]
```

وده مناسب للاختبارات الحالية اللي نواتجها أعداد صحيحة ممثلة كـ floats.

لكن في العمليات الحسابية اللي فيها floating-point precision errors، المقارنة المباشرة ممكن تفشل حتى لو النتيجتين متقاربتين جداً.

ساعتها الأفضل نستخدم tolerance:

```
fabsf(result.data[idx] - expected.data[idx]) > EPSILON
```

مع إضافة:

```
#include <math.h>
```

وتعريف قيمة مناسبة لـ `EPSILON`.

هنحتاج ده لما نبدأ نختبر عمليات فيها نواتج عشرية وحسابات floating point أكتر.

---

### ملخص الـ Testing Setup

دلوقتي عندنا الـ structure دي:

```
test/
├── helpers.h
├── run_tests.sh
├── test_dummy.c
└── test_mat_mul.c
```

وعندنا 3 أجزاء أساسية:

1. **Test Cases:** بنكتب فيها الحالات اللي عاوزين نختبرها، زي `test_mat_mul_square` و `test_mat_mul_vec`.
    
2. **Test Helpers:** functions مشتركة بنستخدمها في الاختبارات، زي `mat_eq`.
    
3. **Test Runner:** script مسؤولة عن تشغيل كل الـ tests وعرض نتيجة كل واحد.
    

وكمان خلينا الـ Makefile يكتشف الـ tests تلقائياً ويعملها build ويربطها بالـ library object files.

كده بقينا نقدر نضيف test جديد جوة `test` directory، ونعمل:

```
make test
```

بدل ما نعمل compile و run لكل test بإيدينا.