# PCG – A Family of Better Random Number Generators

**Lecture:** Melissa O’Neill — Stanford EE380 Computer Systems Colloquium  
**Date:** February 18, 2015  
**Video:** https://www.youtube.com/watch?v=45Oet5qjlms

---

تخيل إن عندنا برنامج بيعمل simulation أو game أو بيستخدم random numbers في algorithm، وقررنا نستخدم أول Random Number Generator موجود في اللغة.

هل معنى إن الأرقام شكلها عشوائي إنها فعلاً good random numbers؟ وهل الـ RNG اللي سريع يبقى بالضرورة كويس؟ وهل ممكن نعرف الرقم الجاي من شوية أرقام طلعت قبل كدة؟

دي الأسئلة الأساسية اللي بتدور حواليها المحاضرة.


---

## يعني إيه Random Number Generator (RNG)؟

الـ **Random Number Generator** هو algorithm مسؤول عن إنتاج sequence من الأرقام اللي المفروض تتصرف بشكل عشوائي.

بنستخدمه في حاجات كتير، زي:
- Simulations.
- Games.
- Monte Carlo algorithms.
- Scientific computing.
- Generating test data.
- Machine learning وبعض تطبيقات optimization.

بس خلي بالك: الكمبيوتر في العادة مش بيطلع أرقام عشوائية من لا شيء. غالباً بيستخدم algorithm بياخد قيمة ابتدائية ويطلع منها sequence من الأرقام.

وده بياخدنا لنوع مهم اسمه **Pseudo-Random Number Generator (PRNG)**.

---

### True Randomness vs Pseudo-Randomness

فيه فرق بين نوعين من الـ randomness:

**1. True Randomness**

بنحصل عليه من physical phenomena، زي قياس noise إلكتروني أو ظواهر طبيعية تانية. المصدر نفسه بيكون physical، وبعد كدة بنحتاج نعالج البيانات ونقلل أي bias موجود فيها.

**2. Pseudo-Randomness**

هنا بنستخدم algorithm رياضي علشان نولد sequence من الأرقام اللي إحصائياً شكلها عشوائي.

الـ PRNG بيكون deterministic؛ بمعنى إن لو استخدمنا نفس الـ algorithm ونفس البداية، هنحصل على نفس sequence.

وده مش عيب بالضرورة. بالعكس، في الـ simulations ممكن نحتاج نعيد نفس التجربة بنفس النتائج، وده بنحققه باستخدام نفس الـ seed.

### يعني إيه Seed؟

الـ **Seed** هي القيمة الابتدائية اللي بنبدأ منها تشغيل الـ PRNG.

مثلاً:

```c
srand(1234);
```

لو استخدمنا نفس الـ seed مع نفس implementation، هنحصل على نفس sequence في كل مرة.

لكن لو غيرنا الـ seed، غالباً هنبدأ sequence مختلفة.

خلي بالك إن تغيير الـ seed مش معناه إن الـ algorithm بقى أقوى أو إن الأرقام بقت ذات جودة أعلى؛ جودة الـ RNG مرتبطة بتصميم الـ algorithm نفسه، مش بمجرد تغيير seed.

---

### تشبيه الـ Codebook

ممكن نفهم الـ PRNG عن طريق تشبيهه بكتاب ضخم جداً مليان random numbers.

تخيل إن عندنا كتاب فيه sequence طويلة جداً من الأرقام، والـ seed بتحدد هنبدأ القراءة منين في الكتاب.

الـ PRNG مش بيخزن الكتاب كله في الذاكرة؛ هو بيحسب الرقم التالي باستخدام الـ internal state والـ algorithm.

يعني:

- الـ algorithm هو الطريقة اللي بنحسب بيها الأرقام.
- الـ state بتمثل إحنا وصلنا لفين في الـ sequence.
- الـ seed بتحدد نقطة البداية.

لو عرفنا الـ algorithm والـ seed، نقدر نعيد إنتاج نفس sequence.

ولو حد قدر يعرف الـ internal state الحالي، ممكن في generators كتير يتوقع الأرقام الجاية.

---

## إيه مواصفات الـ Good RNG؟

مش كفاية إن الـ RNG يكون سريع أو إن الأرقام اللي بيطلعها شكلها random. فيه أكتر من خاصية لازم نبص عليها.

### 1. Statistical Quality

لازم الأرقام تتصرف إحصائياً بالطريقة اللي متوقعينها من random numbers.

مثلاً، لو بنولد أرقام uniformly من 0 إلى 9، فمع عدد كبير من العينات المفروض تكرارات الأرقام تكون قريبة من بعضها.

مش معنى كدة إن كل رقم لازم يظهر نفس عدد المرات بالضبط؛ لكن المفروض ميبقاش فيه انحياز واضح أو pattern غير مرغوب فيه.

كمان بنهتم بالعلاقات بين الأرقام المتتالية، مش بس بتوزيع كل رقم لوحده.

### 2. Uniformity

الـ **Uniform Distribution** معناها إن كل قيمة في المجال المحدد لها نفس الاحتمال.

مثلاً، لو عندنا random integer من 0 إلى 9، فكل قيمة المفروض يكون لها probability متساوية، وهي 1/10.

وده مختلف عن إننا نولد random numbers من Normal Distribution؛ لأن في الحالة دي القيم مش متساوية الاحتمال، وبتكون القيم القريبة من الـ mean أكثر شيوعاً.

### 3. Unpredictability

المفروض يكون صعب على أي حد يتوقع الأرقام الجاية بعد ما يشوف شوية outputs سابقة.

ودي خاصية مهمة جداً لو بنستخدم random numbers في حاجة مرتبطة بالعدالة أو الأمن.

لكن خلي بالك: الـ Statistical Quality والـ Unpredictability مش نفس الحاجة.

ممكن sequence تعدي statistical tests ومع ذلك تكون predictable لو حد عرف الـ algorithm أو قدر يستنتج الـ state.

### 4. Correctness and Mathematical Foundation

مهم إن الـ RNG يكون مبني على algorithm مفهوم وليه خصائص رياضية نقدر نحللها، مش مجرد شوية operations بتطلع أرقام شكلها عشوائي.

ومن الحاجات اللي بندرسها هنا الـ period، والـ uniformity، والـ behavior بتاع state transition.

### 5. Performance

لازم نراعي:

- سرعة توليد الأرقام.
- حجم الـ internal state والذاكرة المطلوبة.
- حجم وتعقيد الكود.

فيه generators ممكن تكون statistically good لكنها بطيئة أو بتحتاج memory كبيرة، وده مش مناسب لكل التطبيقات.

### 6. Multiple Streams and Useful Features

في بعض التطبيقات، خصوصاً الـ parallel simulations، بنحتاج أكتر من sequence مستقلة عن بعضها.

كمان فيه features مفيدة زي **Jump Ahead**، ودي بتسمح إننا نوصل لمكان متقدم في الـ sequence من غير ما نولد كل الأرقام اللي قبله واحدة واحدة.

---

## إزاي نقيس جودة الـ RNG؟

مينفعش نحكم على الـ RNG من كام رقم طلعهم ونقول إنهم شكلهم random.

لازم نستخدم statistical tests على عدد كبير من القيم علشان نحاول نكتشف patterns أو deviations عن السلوك المتوقع.

### TestU01

واحدة من أشهر المكتبات المستخدمة لاختبار الـ random number generators هي **TestU01**.

بتوفر مجموعة كبيرة من statistical tests، وكمان test batteries جاهزة بأحجام مختلفة.

من أشهرها:

- **SmallCrush:** مجموعة اختبارات صغيرة وسريعة، تنفع كفحص مبدئي.
- **Crush:** اختبارات أكثر وأعمق.
- **BigCrush:** مجموعة اختبارات أكبر وأشد، وبتحتاج وقت وبيانات أكثر.

الفكرة إن كل test ممكن يكشف نوع مختلف من العيوب. فكون generator عدى test واحد مش معناه إنه perfect.

ولو generator فشل في test، ده معناه إن الاختبار اكتشف سلوكاً غير متوافق مع التوقعات الإحصائية؛ مش بالضرورة إن كل رقم بيطلعه غلط.

---

## مشاكل في بعض الـ Random Number Generators المستخدمة

المحاضرة بتناقش إن بعض الـ RNGs المشهورة عندها weaknesses في جانب أو أكتر من الجوانب اللي اتكلمنا عنها.

### Linear Congruential Generator (LCG)

ده واحد من أبسط وأشهر أنواع الـ PRNGs.

بيستخدم المعادلة دي علشان يحسب الـ next state:

\[
X_{n+1} = (aX_n + c) \bmod m
\]

حيث:

- \(X_n\): الـ current state.
- \(a\): multiplier.
- \(c\): increment.
- \(m\): modulus.

يعني كل مرة بنضرب الـ state الحالية في multiplier، ونضيف increment، وبعد كدة ناخد remainder بالنسبة إلى modulus.

مثال مبسط في C:

```c
#include <stdint.h>

#define A 1664525u
#define C 1013904223u

uint32_t next_lcg(uint32_t *state)
{
    *state = A * (*state) + C;
    return *state;
}
```

هنا لأننا بنستخدم `uint32_t`، فالـ unsigned arithmetic بتلف modulo \(2^{32}\). المثال للتوضيح فقط، ومش معناه إن أي اختيار للـ constants هيطلع generator بجودة كويسة.

### إيه مشكلة الـ LCG؟

الـ LCG سريع وبسيط، لكن الـ sequence اللي بيولدها ممكن يكون فيها statistical patterns واضحة.

وكمان طريقة تحديث الـ state بسيطة جداً؛ فلو حد عرف شوية outputs والـ parameters، ممكن يستنتج الـ state ويتوقع القيم الجاية.

مثلاً، لو عرفنا الـ modulus ومعانا ثلاث قيم متتالية، ففي حالات مناسبة نقدر نستخدم المعادلات لاستخراج الـ multiplier والـ increment.

فالمشكلة مش إن الـ LCG مش بيولد أرقام مختلفة؛ المشكلة إن شكل sequence ودرجة صعوبة التنبؤ بيها مش بالضرورة يحققوا المطلوب.

### XorShift

الـ XorShift family بتستخدم عمليات bitwise بسيطة، زي:

- XOR (`^`).
- Shift left (`<<`).
- Shift right (`>>`).

العمليات دي سريعة جداً، وبتخلي التنفيذ بسيط.

لكن الـ XorShift generators مبنية على عمليات خطية على مستوى الـ bits، وده ممكن يخلّي statistical tests معينة تكتشف patterns في الـ output.

حتى لو الأرقام شكلها random لما تطبعها، ده مش ضمان إن الـ sequence هتعدي الاختبارات الإحصائية.

### Mersenne Twister

الـ Mersenne Twister مشهور بسبب الـ long period والـ statistical properties الجيدة في استخدامات كتير.

لكن طول الـ period مش معناه تلقائياً إنه غير قابل للتنبؤ، ومش معناه إنه مناسب للـ cryptography.

لو الـ generator بيكشف معلومات كافية عن الـ internal state من خلال الـ output، ممكن في بعض الحالات إعادة بناء الحالة والتنبؤ بالقيم التالية.

كمان حجمه وتعقيده أكبر من generators صغيرة تانية.

**ملحوظة:** المقارنة بين generators لازم تكون حسب الـ variant والـ implementation والاختبار المستخدم؛ مش صح نحكم على كل أفراد family واحدة بحكم واحد مطلق.

---

## Statistical Randomness vs Unpredictability

دي نقطة مهمة جداً ولازم نفرق بينهم.

تخيل إن عندي ملف فيه sequence أرقام شكلها عشوائي، وكل ما تفتح الملف تلاقي نفس الأرقام بالترتيب.

ممكن الأرقام دي تعدي بعض statistical tests، لكن لو عرفت الملف أو الـ sequence، هقدر أتوقع كل رقم جاي بسهولة.

إذن:

- **Statistical quality:** هل الـ output بيشبه random data من الناحية الإحصائية؟
- **Unpredictability:** هل نقدر نتوقع الـ future outputs بعد ما نشوف outputs سابقة؟

ممكن generator يكون جيد في واحدة وضعيف في التانية.

وده سبب إننا محتاجين نبص على أكتر من metric لما نقيم RNG.

---

## PCG – Permuted Congruential Generator

بعد ما عرفنا مشاكل بعض الـ generators، نقدر نفهم الفكرة الأساسية وراء PCG.

الـ **PCG** اختصار لـ **Permuted Congruential Generator**.

الفكرة مش إننا نرمي الـ LCG ونبدأ من الصفر؛ لكن إننا نستخدمه كجزء من generator أكبر، ونضيف output function تعمل permutation للـ state علشان نحسّن جودة الأرقام اللي بنرجعها للمستخدم.

الـ PCG بيتكون من جزئين أساسيين:

### 1. State-Transition Function

دي مسؤولة عن تحديث الـ internal state كل مرة نطلب فيها random number.

PCG بيستخدم LCG كـ state-transition function:

\[
state_{next} = state_{old} \times multiplier + increment
\]

والحساب بيكون modulo حجم الـ state.

الـ LCG هنا مش مسؤول لوحده عن جودة الـ output النهائية؛ هو مسؤول عن تحريك الـ state بطريقة سريعة وليها خصائص رياضية مفيدة.

### 2. Output Function

بعد كدة بنستخدم **Permutation Function** علشان نحول الـ state إلى الـ output اللي هيرجع للمستخدم.

يعني بدل ما نرجع الـ state زي ما هي، بنعمل عليها transformation مصممة علشان تحسن شكل الـ output وتخفي الأنماط المباشرة الموجودة في الـ state.

بشكل تصوري:

```text
Old State
    |
    v
LCG State Transition
    |
    v
New Internal State

Old State (used by output function)
    |
    v
Permutation Function
    |
    v
Random Output
```

الفكرة المهمة إن الـ state transition والـ output function ليهم وظيفتين مختلفتين:

- الـ State Transition مسؤولة عن تحديث الحالة الداخلية.
- الـ Output Function مسؤولة عن تكوين القيمة اللي بنعرضها للمستخدم.

وده هو جوهر كلمة **Permuted** في PCG.

---

### ليه نستخدم LCG لو هو عنده مشاكل؟

لأن وجود weakness في استخدام LCG كـ complete random generator مش معناه إن كل خواصه سيئة.

الـ LCG عنده مميزات مهمة:

- سريع جداً.
- صغير وبسيط في الكود.
- محتاج مساحة قليلة للـ state.
- ليه mathematical properties معروفة.

PCG بيستفيد من الجزء ده، ويضيف permutation للـ output بدلاً من الاعتماد على الـ raw LCG state مباشرة.

بالتالي بنحاول نجمع بين سرعة وبساطة الـ LCG وجودة أفضل في الـ output.

---

## Multiple Streams

في بعض التطبيقات ممكن يكون عندنا أكثر من process أو thread، وكل واحد محتاج يولد random numbers.

لو كلهم بيستخدموا نفس sequence، ممكن يحصل overlap أو إنهم يستهلكوا أجزاء متداخلة من نفس الـ sequence، وده ممكن يؤثر على الـ simulation.

الـ **Multiple Streams** بتسمح بإننا نستخدم sequences مختلفة ضمن نفس عائلة الـ generator.

PCG بيدعم فكرة الـ streams، وده مفيد في الـ parallel computing والـ simulations اللي محتاجة مصادر متعددة من الـ pseudorandom numbers.

خلي بالك إن وجود streams مختلفة مش معناه إننا أثبتنا استقلالها إحصائياً لكل استخدام؛ لازم نختار generator مناسب ونراعي طريقة تقسيم الـ streams.

---

## Period

الـ **Period** هو عدد الخطوات أو القيم اللي يقدر الـ generator ينتجها قبل ما يرجع لنفس الـ state وتبدأ الـ sequence تتكرر.

مثلاً، لو period بتاع generator هو \(N\)، فبعد عدد خطوات معين يقدر يرجع لنفس الحالة اللي بدأ منها، وبالتالي تتكرر نفس sequence.

كل ما الـ period يكون أكبر، بنقدر نولد sequence أطول قبل التكرار.

لكن خلي بالك:

- الـ Long period مش معناه بالضرورة إن الـ statistical quality ممتازة.
- والـ Long period مش معناه إن الـ generator secure.
- والـ Long period مش معناه إن الـ sequence غير قابلة للتنبؤ.

دي خصائص مختلفة ولازم تتقاس بشكل منفصل.

---

## Jump Ahead

ميزة **Jump Ahead** بتسمح للـ generator إنه ينتقل لموضع متقدم في الـ sequence من غير ما نحتاج نولد كل القيم اللي بين الموضع الحالي والموضع المطلوب.

مثلاً، لو عاوزين نبدأ simulation من نقطة بعيدة في الـ sequence، بدل ما نعمل generate لمليون رقم ونتخلص منهم، ممكن نستخدم jump-ahead operation لو الـ generator بيدعمها.

الميزة دي مفيدة جداً في التطبيقات اللي بتقسم الشغل على أكثر من thread أو بتحتاج reproducible streams.

---

## هل PCG Cryptographically Secure؟

لازم نفرق بين إن الـ generator يكون صعب التنبؤ وبين إنه يكون **Cryptographically Secure**.

PCG مصمم علشان يكون أقل قابلية للتنبؤ من عدد من الـ general-purpose RNGs، لكن ده مش معناه إنه بديل للـ cryptographic random number generators.

لو التطبيق متعلق بـ:

- Password generation.
- Encryption keys.
- Security tokens.
- Nonces أو secrets لازم تفضل غير قابلة للتوقع.

لازم نستخدم CSPRNG مناسب للنظام واللغة، مش PCG لمجرد إنه statistically good.

الـ statistical tests لوحدها مش بتثبت إن generator آمن cryptographically.

---

## الخلاصة

اللي عاوزين نخرج بيه من المحاضرة هو إن تقييم الـ Random Number Generator مش بيكون بمجرد إننا نشوف أرقام مختلفة أو نحسب السرعة.

لازم نهتم بمجموعة خصائص مع بعض:

- Statistical quality.
- Uniformity.
- Unpredictability.
- Correctness and mathematical foundations.
- Speed and memory usage.
- Period.
- Multiple streams and useful features.

والـ PCG بيقدم فكرة بسيطة لكن مهمة: استخدام LCG لتحديث الـ internal state، وبعدها استخدام permutation function لإنتاج output بجودة إحصائية أفضل وصعوبة أكبر في التنبؤ.

**أهم نقطة:** Random-looking output مش بالضرورة معناه good RNG، وgood statistical RNG مش بالضرورة معناه cryptographically secure RNG.

---

## Important Terms

| Term | Meaning |
|---|---|
| RNG | Random Number Generator |
| PRNG | Pseudo-Random Number Generator |
| Seed | القيمة الابتدائية اللي بتحدد بداية sequence |
| State | الحالة الداخلية للـ generator |
| Period | طول الـ sequence قبل تكرار الحالة |
| Uniformity | تساوي احتمالات القيم داخل المجال |
| Statistical Tests | اختبارات بتكشف الانحياز والأنماط الإحصائية |
| LCG | Linear Congruential Generator |
| PCG | Permuted Congruential Generator |
| Output Function | تحويل الـ internal state إلى القيمة الناتجة |
| State Transition | تحديث الـ internal state |
| Stream | sequence مستقلة أو مخصصة ضمن generator family |
| Jump Ahead | الانتقال لموضع متقدم في sequence بسرعة |
| CSPRNG | Cryptographically Secure Pseudo-Random Number Generator |

---

## References

- [Original Stanford lecture](https://www.youtube.com/watch?v=45Oet5qjlms)
- [Stanford EE380 lecture abstract](https://web.stanford.edu/class/ee380/Abstracts/150218.html)
- [Melissa O’Neill — PCG overview](https://www.pcg-random.org/)
- [Random Number Generation Basics](https://www.pcg-random.org/rng-basics.html)
- [Empirical Statistical Tests](https://www.pcg-random.org/statistical-tests.html)
- [Predictability](https://www.pcg-random.org/predictability.html)
