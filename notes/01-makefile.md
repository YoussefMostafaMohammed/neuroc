تخيل ان عندنا فايل main.c وعاوزين نعمله compile و run 
الطريقة الاولى المتاحة هي اننا نستخدم ال terminal ونعمل run لل commands اللي بتعمل compile و run 
زي كدة

```c
#include <stdio.h>

int main(void){
	printf("hello world");
	return 0;
}
```

```bash
	gcc main.c -o main # compile + link
	./main # run the program
```

دلوقتي عندنا executable اسمه main اتكريت ونقدر نعمله run. خلي بالك إن `main.o` مش executable؛ دا object file ومينفعش نعمله run مباشرة.

ولو عاوزين نفصل ال compilation عن ال linking بنعمل كدة:

```bash
	gcc -c main.c -o main.o # compile only: create object file
	gcc main.o -o main      # link: create executable
	./main                  # run the executable
```

طب افرض بقى البروجيكت بتاعنا بقى مكون من كذا .c فايل وكذا lib هنا ال commands بتبدأ تكون اطول واصعب في الكتابة ففي طريقة تانيه نكتب بيها ال commands و هي ال makefile 

---
# يعني ايه makefile:

الـ **Makefile** هو ملف بتكتب فيه تعليمات للـ `make` tool علشان يعرف إزاي يبني (Build) مشروعك.
يعني بدل ما تكتب أوامر الـ compilation والـ linking بنفسك كل مرة، بتكتبها مرة واحدة في Makefile. وMake بتقارن timestamps بتاعة الـ target والـ prerequisites علشان تحدد إذا كان محتاج rebuild ولا لأ.

### نعمل compile ل Target

الـ Make عندها built-in implicit rules تقدر بيها تعمل build لبعض ال targets من غير ما تكتب recipe بنفسك في ال Makefile.
نفترض اننا عاوزين نستخدم make علشان نعمل build لل project اللي فوق؛ طالما عندنا `main.c` نقدر نكتب الكوماند دا حتى لو مفيش rule مكتوبة مخصوص للـ main:

```bash
make main
```

كدة Make هتستخدم ال built-in implicit rule المناسبة علشان تعمل compile و link لملف `main.c` وتطلع executable اسمه `main`، والكوماند بيكون تقريباً:
```bash
cc     main.c   -o main
```

### نعمل Run لل Target:

طب افرض بقى عاوز اعمل run
هنا بقى هنبدأ نعدل في ال makefile

```Makefile 
run: main
	./main
```

لاحظ اننا حددنا `main` كـ prerequisite للـ `run`. كدة Make هتتأكد الأول إن target اسمه `main` موجود ومحدّث، ولو مش موجود أو محتاج rebuild هتعمله قبل ما تنفذ run.
لو سبناها كدة، الـ rule هتحاول تعمل run بس من غير ما تطلب من Make تبني `main` الأول:
```Makefile
run:
	./main
```

وبعد كدة عملنا 

```bash
make run
#errorفي 
#./main
#make: ./main: No such file or directory
#make: *** [Makefile:4: run] Error 127
```

ففي الحالة دي لازم نخلي `run` depend على `main` في ال Makefile، علشان Make تعمل build للـ executable الأول لو مش موجود أو لو أي prerequisite اتغير، وبعد كدة تنفذ أمر الـ run.

---
### نعمل Clean لل Target

هنا هنضيف rule تانية اسمها `clean`
```Makefile
run: main
	./main

clean: 
	rm -f main
```
`-f` بتخلي `rm` متطلعش error لمجرد إن `main` مش موجود، وبتمنع التأكيد التفاعلي في حالات الحذف العادية.

برضو نقدر نستخدم make variable $(RM)
الـ Make variable `$(RM)` قيمتها الافتراضية في GNU Make هي `rm -f`، وممكن تتغير.

```Makefile
run: main
	./main

clean: 
	$(RM) main
```

حلو جدا 

---
### ال PHONY keyword
بس دلوقتي في مشكله 
احنا دلوقتي علشان نعمل build ل target اسمه main 
كنا بنكتب make main طب افرض ان في فايل اسمة clean في ال directory بتاعتنا وعملنا make clean 
هنا هنواجة مشكله ان ال makefile هيفتتكر اننا عاوزين نعمل build ل target اسمة clean
طب نعرف ازاي ال make ان مفيش تارجت اسمه clean 
هنا الحل اننا نستخدم PHONY 

```Makefile
CFLAGS = -Wall -Wextra

all: main

run: main
	./main
	
clean: 
	$(RM) main

.PHONY: clean all run
```

هنا `.PHONY` بتقول للـ Make إن `clean` و`all` و`run` targets وهمية (مش ملفات output حقيقية)، وبالتالي تنفذ recipes بتاعتها حتى لو فيه ملف بنفس الاسم موجود.
ملحوظة: ما نحطش `main` في `.PHONY` هنا، لأن `main` هو executable حقيقي وعاوزين Make تقارن timestamps بتاعته بالـ prerequisites.

ولاحظ إننا ضفنا `all` rule بتعمل build للـ `main`، وضفنا `CFLAGS` علشان نمرر options للـ C compiler. وبما إن `all` أول target في الملف، فمجرد كتابة `make` هتعمل `make all` تلقائياً. 

---
### ازاي نعمل feedback compile loop:
بمعنى اننا عاوزين نعمل rule اسمها `watch` تفضل تراقب ملفات الـ source، وكل ما يحصل تغيير في ملف من الملفات دي تشغل Make تاني.

علشان نعمل كدة هنستخدم tool اسمها `entr`، ودي بتاخد list بالملفات اللي عاوزين نراقبها، وتشغل command لما يحصل تغيير في واحد منها.

```bash
ls *.c | entr -c make                 # build on each change
ls *.c | entr -c -s 'make run'         # build and run on each change
```

`-c` بتعمل clear للـ screen قبل تشغيل الأمر، و`-s` بتشغل الأمر عن طريق shell علشان نقدر نكتب command مكوّن من أكتر من كلمة.
ملحوظة: `entr` بتراقب الملفات اللي وصلتلها في الـ input list؛ لو أنشأت source file جديد بعد تشغيلها، محتاج تعيد تشغيل `entr` أو تستخدم أسلوب يراقب directory changes. وكمان الـ command هنا بيراقب source files بس، مش الـ Makefile نفسه.


```Makefile
CFLAGS = -Wall -Wextra

all: main

run: main
	./main

watch:
	ls *.c | entr -c -s 'make run'

clean: 
	$(RM) main

.PHONY: clean all run watch
```

---

### اخفاء ال command
لاحظ اننا لما بنعمل make run بيطبعلنا ال command اللي بينفذ لو عاوزين نخفي الكوماند بنستخدم @ قبل الكوماند 

```Makefile
CFLAGS = -Wall -Wextra

all: main

run: main
	@./main

watch:
	@ls *.c | entr -c -s 'make run'

clean: 
	@$(RM) main

.PHONY: clean all run watch
```

كدة الـ Make مش هتطبع سطر الأمر نفسه لو قبله `@`، لكن output البرنامج نفسه لسه هيظهر. وأي recipe مش مسبوقة بـ `@` هتفضل Make تطبع الأمر بتاعها.


---
### نعمل Compile لأكتر من .c file
`rnd.h`
```c
#ifndef RND_H_
#define RND_H_

float generate_rndf(void);

#endif
```

`rnd.c`
```c
#include "rnd.h"
#include <stdlib.h>

float generate_rndf(void){
  return (float)rand() / (float)RAND_MAX;
}
```

خلي بالك إن `rand()` و `RAND_MAX` نوعهم integer، فلازم نعمل cast قبل القسمة علشان تحصل floating-point division مش integer division. النتيجة هنا في المدى من `0.0` لحد `1.0`. ولازم لو عاوزين sequence مختلفة بين مرات تشغيل البرنامج نعمل `srand()` مرة واحدة في بداية `main`، مش جوة الدالة دي.

`main.c`
```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "rnd.h"

int main(void)
{
  srand((unsigned int)time(NULL));
  printf("you won %0.2f\n", generate_rndf());
  return 0;
}
```

دلوقتي هنواجه مشكلة: قبل كدة Make كانت بتستخدم built-in rule علشان تبني `main` من `main.c`. لكن لما ضفنا `rnd.c` لازم نوضح إن `main` محتاجة الملفين دول، وإلا الـ linker مش هيلاقي implementation بتاعة `generate_rndf()` وهيطلع undefined reference. 

`makefile`
```
CFLAGS = -Wall -Wextra

all: main

main: main.c rnd.c
	$(CC) $(CFLAGS) $^ -o $@

run: main
	@./main

watch:
	@ls *.c | entr -c make run

clean:
	@$(RM) main

.PHONY: all run watch clean
```

في حاجة مهمة: دلوقتي علشان نقول للـ Make إن `main` بتعتمد على `rnd.c` كتبنا recipe كاملة. فيه حل أبسط: نكتب الـ prerequisites بس ونسيب Make تستخدم ال built-in implicit rule بتاعتها.
لما Make تلاقي target اسمه `main` وملف `main.c`، تقدر تستخدم ال built-in implicit rule `%: %.c` لبناء executable من C sources، وتضيف `main.c` مع الـ prerequisites اللي كتبناها. بالتالي الأمر بيكون تقريباً `cc main.c rnd.c -o main`:

```
CFLAGS = -Wall -Wextra

all: main

main: rnd.c

run: main
	@./main

watch:
	@ls *.c | entr -c make run

clean:
	@$(RM) main

.PHONY: all run watch clean

```

---
### تظبيط ال project structure 
لحد دلوقتي كل ال src كانو موجودين في ال root بتاع ال project دي ال tree 

```bash
…/projects/mat ❯ tree
.
├── main.c
├── Makefile
├── rnd.c
└── rnd.h
```


دلوقتي عاوزين نعمل src directory

```bash
…/projects/mat ❯ tree
.
├── Makefile
└── src
    ├── main.c
    ├── rnd.c
    └── rnd.h

2 directories, 4 files
```

لو سبنا الدنيا كدة، Make مش هتلاقي ملفات الـ source بالاسم القديم في root؛ محتاجين نعرفها إن ملفات الـ source بقت جوة `src`.
`makeFile`
``` 
CFLAGS = -Wall -Wextra
VPATH= src

all: main

main: rnd.c

run: main
	@./main

watch:
	@find src -type f | entr -c -s 'make run'

clean:
	@$(RM) main

.PHONY: all run watch clean
```

استخدمنا `VPATH` علشان نقول لـ Make تدور على الـ prerequisites والـ source files جوة `src` لو مش لاقياها في ال directory الحالي.
ملحوظة مهمة: `VPATH` بتأثر على بحث Make عن الملفات، لكنها مش بتقول للـ C compiler يدور على header files. دي مسؤولية `-I` في `CPPFLAGS`. في المرحلة دي تقدر تكتب في `main.c` مثلاً `#include "rnd/rnd.h"`؛ وبعد ما نضيف auto-detect للـ include directories هنقدر نختصرها إلى `#include "rnd.h"`. 

---
### ال Separate compilation

دلوقتي ممكن نخلي `main` بدل ما تعتمد مباشرة على ملفات الـ `.c` تعتمد على ملفات الـ `.o`، اللي هي الـ object files. ودي اسمها separate compilation.

هتقولي دا مفيد في ايه 
هقولك اننا دلوقتي مش مضطرين نعمل compile لل project كله وممكن نعمل compile لل حاجات اللي حصل فيها تغيير بس 
ودا هيوفر وقت لو البروجيكت بقى كبير وبدا ياخد وقت طويل في ال compilation


```makefile
CFLAGS = -Wall -Wextra
VPATH= src

all: main

main: main.o rnd.o

main.o: main.c

rnd.o: rnd.c

run: main
	@./main

watch:
	@find src -type f | entr -c -s 'make run'

clean:
	@$(RM) main *.o

.PHONY: all run watch clean
```


لاحظ إن فيه built-in implicit rules لـ `main.o` و `rnd.o` برضو، وMake تقدر تستخدمها لتحويل `.c` إلى `.o`، وبعد كدة تعمل link للـ object files.
دلوقتي لو استخدمنا `make watch`، Make هتعيد compile للـ object file اللي اتغير الـ source بتاعه، وبعد كدة تعمل linking للـ executable لو محتاج. في المرحلة دي لسه الـ header dependencies مش متسجلة تلقائياً؛ هنعالج النقطة دي بعد شوية.


---
### نعمل auto detect 

الوضع حاليا اننا كل ما هنكريت lib جديدة محتاجين ندخل جوة ال Makefile ونعرف ال make عليها
بس دا مش هيستمر
محتاجين نخلي ال makefile يتعرف تلقائيا على ال libs دي من غير ما اغير فيه اي حاجة

```bash
…/projects/mat ❯ tree
.
├── Makefile
└── src
    ├── main.c
    ├── rnd
    │   ├── rnd.c
    │   └── rnd.h
    └── vec
        ├── vec.c
        └── vec.h

4 directories, 6 files
```


```makefile
CFLAGS = -Wall -Wextra

SRC = src

VPATH = $(SRC)

LIB_SRCS = $(wildcard $(SRC)/*/*.c)
# wildcard pattern هنا بيكتشف libraries في مستوى directory واحد تحت src فقط
LIB_OBJS = $(patsubst $(SRC)/%.c,%.o,$(LIB_SRCS))

all: main

main: main.o $(LIB_OBJS)

# Rule لتحويل أي source file جوة SRC إلى object file مع الحفاظ على ال directory structure
%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

run: main
	@./main

watch:
	@find $(SRC) -type f | entr -c -s 'make run'

clean:
	@$(RM) main *.o

.PHONY: all run watch clean
```


---
### هنعمل dedicated directory لل build
لحد دلوقتي في مشكلة هي إننا كل ما بنعمل build، ملفات الـ output زي الـ object files والـ executable بتكون في root بتاع الـ project. عاوزين نفصل ملفات الـ build في directory مستقلة.

كمان لازم نكتب link recipe صريحة هنا لأن الـ executable target بيعتمد على `obj/main.o` مش `main.o` في root، وبالتالي مش هنقدر نعتمد على built-in link rule بالشكل المعتاد:

```makefile
CC=gcc
CFLAGS = -Wall -Wextra
LDFLAGS=

SRC=src

OBJ=obj

LIB_SRCS=$(wildcard $(SRC)/*/*.c)

LIB_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(LIB_SRCS))

all: main

main: $(OBJ)/main.o $(LIB_OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: main
	@./main

watch:
	@find $(SRC) -type f | entr -c -s 'make run'

clean:
	@rm -rf main *.o $(OBJ)

.PHONY: all run watch clean debug

debug:
	@echo LIB_SRCS = $(LIB_SRCS)
	@echo LIB_OBJS = $(LIB_OBJS)
```

---
### ال Header file dependancies

لحد دلوقتي الدنيا زي الفل بس عاوزك تلاحظ معايا حاجة 
انت دلوقتي لما بتعدل vec.c بيحصلها recompile بس لما بتعدل vec.h ال make مش بتشوف التغيير دا
دا لان ال make مش عارفة حاجة عن ال header files اللي عندك ومش بتعملها track 
لو استخدمنا `-MMD` كـ compiler flag، هنخلي GCC يولّد dependency file لكل object file، والملف ده بيحتوي على الـ source file والـ user header files اللي الـ source بيعتمد عليها.

`-MMD` بيستبعد system headers، بينما `-MD` بيضم system headers كمان. وممكن نضيف `-MP` علشان GCC يولّد dummy rules للـ headers، وده يمنع مشاكل لو header اتمسح أو اتغير اسمه ولسه فيه `.d` قديم بيشاور عليه.

```makefile
CC=gcc
CFLAGS = -Wall -Wextra -MMD -MP
LDFLAGS=

SRC=src

OBJ=obj

LIB_SRCS=$(wildcard $(SRC)/*/*.c)

LIB_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(LIB_SRCS))

all: main

main: $(OBJ)/main.o $(LIB_OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: main
	@./main

watch:
	@find $(SRC) -type f | entr -c -s 'make run'

clean:
	@rm -rf main *.o $(OBJ)

.PHONY: all run watch clean debug

debug:
	@echo LIB_SRCS = $(LIB_SRCS)
	@echo LIB_OBJS = $(LIB_OBJS)
```
وال tree بتاعتنا هتكون كدة 

```bash

…/projects/mat ❯ tree
.
├── Makefile
├── obj
│   ├── main.d
│   ├── main.o
│   ├── rnd
│   │   ├── rnd.d
│   │   └── rnd.o
│   └── vec
│       ├── vec.d
│       └── vec.o
└── src
    ├── main.c
    ├── rnd
    │   ├── rnd.c
    │   └── rnd.h
    └── vec
        ├── vec.c
        └── vec.h

7 directories, 12 files
```

بس لسه Make مش عارفة dependencies دي؛ GCC عمل generate لملفات `.d` بس Make مش هتقرأها لوحدها. محتاجين نطلب من Make إنها تقرأ الملفات دي باستخدام directive اسمها `-include`.
استخدمنا `-include` مش `include` العادية علشان Make متطلعش error في أول build لو ملفات `.d` لسه مش موجودة. بعد أول compilation، GCC هيولدها وMake هتقرأها في المرات اللي بعدها. 

```Makefile
CC=gcc
CFLAGS = -Wall -Wextra -MMD -MP
LDFLAGS=

SRC=src

OBJ=obj

LIB_SRCS=$(wildcard $(SRC)/*/*.c)
BIN_SRCS=$(wildcard $(SRC)/*.c)
ALL_SRCS= $(BIN_SRCS) $(LIB_SRCS)

DEPS=$(patsubst $(SRC)/%.c,$(OBJ)/%.d,$(ALL_SRCS))

BIN_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(BIN_SRCS))
LIB_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(LIB_SRCS))
ALL_OBJS=$(BIN_OBJS) $(LIB_OBJS)

all: main

main: $(ALL_OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p  $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: main
	@./main

watch:
	@find $(SRC) -type f | entr -c -s 'make run'

clean:
	@rm -rf main *.o $(OBJ)

.PHONY: all run watch clean

-include $(DEPS)

debug:
	@echo ALL_SRCS = $(ALL_SRCS)
	@echo ALL_OBJS = $(ALL_OBJS)
	@echo DEPS= $(DEPS)
```
---
هننظم الدنيا شوية بحيث يكون في directory لل binaries 

```Makefile
CC=gcc
CFLAGS = -Wall -Wextra -MMD -MP
LDFLAGS=
LDLIBS=

NAME=main

SRC=src
OBJ=obj
BIN=bin

LIB_SRCS = $(wildcard $(SRC)/*/*.c)
# السطر ده بيكتشف ملفات libraries الموجودة directory واحدة تحت src
BIN_SRCS= $(wildcard $(SRC)/*.c)
ALL_SRCS= $(BIN_SRCS) $(LIB_SRCS)

DEPS=$(patsubst $(SRC)/%.c,$(OBJ)/%.d,$(ALL_SRCS))
BINS=$(patsubst $(SRC)/%.c,$(BIN)/%,$(BIN_SRCS))

BIN_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(BIN_SRCS))
LIB_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(LIB_SRCS))

all: $(BINS)

$(BIN)/%: $(OBJ)/%.o $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: $(BIN)/$(NAME)
	@./$<

watch:
	@find $(SRC) -type f | entr -c -s 'make run'

clean:
	@rm -rf $(OBJ) $(BIN)

.PHONY: all run watch clean

-include $(DEPS)
```

---
# نعمل header auto detect
دلوقتي عاوزين نخلي الـ Makefile يكتشف directories اللي فيها `.h` files تلقائياً، ويضيفها للـ include search path، بحيث إننا في الـ app نقدر نكتب `#include "rnd.h"` بدل ما نكتب `#include "rnd/rnd.h"`.

خلي بالك: `-I` بتحدد للـ compiler مكان البحث عن الـ headers؛ مش بتسجل dependencies عند Make. تسجيل dependencies بيحصل عن طريق `-MMD` وقراءة ملفات `.d` عن طريق `-include`.

```makefile
CC=gcc
CFLAGS = -Wall -Wextra -MMD -MP
LDFLAGS=
LDLIBS=

NAME=main

SRC=src
OBJ=obj
BIN=bin

# اكتشاف directories اللي فيها header files بشكل recursive
INC_DIRS := $(sort $(shell find $(SRC) -type f -name '*.h' -exec dirname {} \;))
CPPFLAGS += $(addprefix -I,$(INC_DIRS))


LIB_SRCS = $(wildcard $(SRC)/*/*.c)
# السطر ده بيكتشف ملفات libraries الموجودة directory واحدة تحت src
BIN_SRCS= $(wildcard $(SRC)/*.c)
ALL_SRCS= $(BIN_SRCS) $(LIB_SRCS)

DEPS=$(patsubst $(SRC)/%.c,$(OBJ)/%.d,$(ALL_SRCS))
BINS=$(patsubst $(SRC)/%.c,$(BIN)/%,$(BIN_SRCS))

BIN_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(BIN_SRCS))
LIB_OBJS=$(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(LIB_SRCS))

# خلى Make تحتفظ بالـ object files بعد الـ linking بدل ما تعتبرها intermediate files وتمسحها
.SECONDARY: $(BIN_OBJS) $(LIB_OBJS)

all: $(BINS)

$(BIN)/%: $(OBJ)/%.o $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -c -o $@

run: $(BIN)/$(NAME)
	@./$<

watch:
	@find $(SRC) -type f | entr -c -s 'make run'

clean:
	@rm -rf $(OBJ) $(BIN)

.PHONY: all run watch clean

-include $(DEPS)
```

ملحوظة: استخدمنا `.SECONDARY` علشان Make تحتفظ بالـ object files بعد ما تعمل linking. من غيرها ممكن Make تعتبر بعض الـ object files intermediate files وتمسحها بعد بناء الـ executable، وده يخليها تعيد compile في كل مرة.

```bash
.
├── Makefile
└── src
    ├── another.c
    ├── main.c
    ├── rnd
    │   ├── rnd.c
    │   └── rnd.h
    └── vec
        ├── vec.c
        └── vec.h

4 directories, 7 files

```

لاحظ إننا ضفنا `another.c`، وبقى عندنا أكتر من application source file، كل واحد فيهم فيه `main()` مختلفة. لو عملنا link لكل الـ object files مع بعض، هيطلع linker error اسمه `multiple definition of main`، لأن executable واحد مينفعش يكون فيه أكتر من تعريف لـ `main()`. المشكلة كانت في إننا كنا عاملين كدة:
```makefile
main: $(ALL_OBJS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@
```

فـ `$(ALL_OBJS)` بتضيف كل الـ object files، بما فيها `main.o` و `another.o`، وبيحصل link ليهم كلهم في executable واحد وده غلط.
محتاجين كل executable ياخد الـ object file الخاص بالـ application اللي بنبنيه بس، بالإضافة للـ library object files المشتركة. وده اللي بتعمله rule دي:

```makefile
$(BIN)/%: $(OBJ)/%.o $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@
```


--- 
### ملاحظات 
لاحظ الفرق بين `-include` و `CPPFLAGS`:
الـ `-include` دي directive في الـ Makefile بتطلب من Make تقرأ ملفات الـ dependencies اللي GCC ولّدها (`.d`). الملفات دي بتوضح إن كل object file بيعتمد على أنهي source files و header files؛ فلو عدّلت header file، Make تعرف إن الـ object files اللي بتستخدمه محتاجة rebuild، وبعدها تعمل re-link للـ executable لو object file اتغير.
لكن `CPPFLAGS` دي variable بنحط فيها options للـ preprocessor، زي `-I`، وMake بتمررها للـ compiler وقت الـ compilation. والـ `-I` بتحدد للـ compiler directories اللي يدور جواها على header files لما يقابل `#include`.

يعني باختصار: `-include` بتساعد Make تعرف dependencies وتقرر تعمل rebuild لإيه، أما `CPPFLAGS` مع `-I` فبتساعد الـ compiler يلاقي الـ header files. الاتنين مش بديل لبعض.

وملحوظة في أسماء الـ variables: المتعارف عليه في GNU Make هو `CPPFLAGS` للـ preprocessor options و`CFLAGS` للـ C compiler options؛ مش `CCFLAGS`.