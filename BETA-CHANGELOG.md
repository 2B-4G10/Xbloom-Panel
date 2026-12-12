# Beta changelog

Every beta, newest first. 🧪 Betas reach only panels with **Settings → Software update → Beta updates** on. Each one says whether it has reached everyone yet; once it has, its notes are in the main [changelog](CHANGELOG.md) too.

<div dir="rtl" lang="ar">

كل إصدار تجريبي، الأحدث أولًا. 🧪 الإصدارات التجريبية تصل فقط إلى الشاشات التي فُعّلت فيها **الإعدادات ← تحديث البرنامج ← تحديثات تجريبية**. كل إصدار يذكر إن كان قد وصل إلى الجميع، وحين يصل تُضاف ملاحظاته إلى [سجل التغييرات](CHANGELOG.md) الرئيسي أيضًا.

</div>

## 🧪 [4.20.006 beta · build 40](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.20.006-ds.40) · 2026-12-12

<!-- status:v4.20.006-ds.40 -->
> ⏳ **Beta only, for now:** offered to panels with **Beta updates** on. · **تجريبي حاليًا:** يصل فقط إلى الشاشات التي فُعّلت فيها **تحديثات تجريبية**.

> [!TIP]
> **Your coffee on a timer, on Apple Home and Alexa, and stars behind the clock.** Four new things, plus Arabic polish and a newer foundation. Apart from the starry clock, everything new is off or out of the way until you go looking for it.

### ✨ New
- ⏰ **Brew timers on every recipe.** Open any recipe and tap **Timer** at the top: pick a time on the wheels and, if you like, the days of the week, then **Save**. Put the beans in and your cup on the scale beforehand, and the panel starts the brew by itself at that time, with no "Place your cup" question. Pick no days to brew once, or days to repeat every week, and add more timers for other days and times (say 6:30 AM Sun-Thu and 8:00 AM Fri Sat). A bell and the next time sit in the status bar, and the button counts down: **6:30 AM · in 8 h 30 min**. Tap it to see, change or delete a recipe's timers. Works for every recipe, including ones you add later.
- 🏠 **Apple Home and Siri.** Turn on **Apple Home** in **Settings → Apple Home & Alexa** and the panel shows a code: in the Home app on your iPhone tap **+**, **Add Accessory** and scan it. No hub or bridge needed. You get a **Brew coffee** switch that brews your last recipe (turn it off to stop), a **Coffee ready** sensor that opens when your coffee is done, and a switch for each favourite recipe, named after it. Say **"Hey Siri, turn on Brew coffee"**, or use them in your Home automations.
- 🔵 **Alexa.** Turn on **Alexa** on the same screen and say **"Alexa, discover devices"** to an Echo on the same Wi-Fi. It finds **Brew coffee** and your favourite recipes as lights, with no skill to install and no account to link: **"Alexa, turn on Brew coffee"**, or add them to your Alexa routines.
- 🌌 **A live wallpaper behind the clock.** When the screen goes to sleep, the idle clock now sits in a **night sky**: stars twinkle around the time, and every so often a shooting star crosses the screen. Prefer something else? **Settings → Clock options → Wallpaper** has **Steam** (soft coffee steam rising), **Floating dots** (slow bubbles in white, coffee and cream), **Cat** (a ginger cat peeks in, strolls under the clock and knocks a coffee mug over, oops) and **Plain** (black, as before). Picking one shows it straight away; tap to come back.

### 🛠️ Improved
- 🇸🇦 **The clock speaks Arabic.** With the panel in Arabic, the idle clock shows the day and month, the Hijri date and the next prayer in Arabic letters, still drawn in dots: **الاثنين ٢ نوفمبر**, **٢٢ جمادى الأولى ١٤٤٨**, **الظهر ١١:٣٧**. The big time uses Arabic digits too when you've chosen them.
- 📱 **Phone pages in Arabic.** The Wi-Fi setup page and the update page open in Arabic, right to left, when the panel is in Arabic.
- 🔤 **Tidier Arabic screens.** English names, like recipes and Wi-Fi networks, now sit on the right like the Arabic around them. The timer wheels use Arabic digits with ص / م first, the network and password on the QR screen sit on two clear lines, and messages from your xBloom account and from updates are in Arabic too. Brand names on the Double Shot page now show in full.
- 🏷️ **Apple Home and Alexa logos.** Their logos now sit next to their names in **Settings** and on the **Apple Home & Alexa** screen, in English and Arabic. To keep the Settings row tidy, it no longer shows whether they're on; that's on the Apple Home & Alexa screen.
- 🎁 **What's new in your language.** The pop-up after an update lists the changes in Arabic when the panel is in Arabic.

### 🐞 Fixed
- With **العربية · وحدات إنجليزية**, some times and dates read backwards (**41:4 ص** for 4:41 AM, **15'03''** for 3 min 15 s). They now read the right way round.
- In Arabic, words with lam and alef madda, like **مزامنة الآن** (Sync now), showed the two letters apart (**ال آن**). They now join as they should.
- 📶 **Wi-Fi updates that don't give up.** On a weak or busy Wi-Fi, an update could stop partway with **Connection lost. Try again**. The panel now waits out slow moments and, if the connection drops, picks the download up where it stopped instead of failing.
- 🔎 **Update checks that always get an answer.** Checking for an update could fail now and then with **Couldn't check for updates**, most often with **Beta updates** on or several panels on one Wi-Fi, because GitHub limits how often a home can ask. The panel now reads a small update file instead, with no such limit, and only falls back to the old way if that file can't be reached.

### 🔧 Under the hood
- 🚀 **A newer foundation.** The panel now runs on Espressif's latest base: Arduino core 4.0 on ESP-IDF 6.1 (platform 61.04.00), with the newer Bluetooth library (NimBLE 2.6.0) and newer encryption for your xBloom account and updates. Each update download is checked as before, and panels on older versions update over Wi-Fi as usual.

### 💡 Good to know
- Up to 8 timers across all your recipes. They keep their times through a restart or a power cut. If the xBloom isn't connected when a time comes, the panel keeps trying for 15 minutes, then tells you it didn't brew. A repeating timer brews on every day it's set for, so refill the beans the night before or delete the timer.
- Apple Home is off until you turn it on, and turning it on or off restarts the panel. Each panel gets its own code. **Remove from Apple Home** on the same screen lets you add it to a different home.
- A brew from Apple Home or Siri starts as soon as a cup is on the scale. With no cup, the panel lights up and asks for one, starts a few seconds after you put it down, and calls the brew off after 2 minutes.
- For a notification when your coffee is ready: in the Home app, open **Coffee ready**, then **Settings → Status and Notifications** and turn on **Allow Notifications**.
- The machine's name now shows only on the **xBloom** tab: its old row in **Settings** made way for **Apple Home & Alexa**.
- Alexa is off until you turn it on, and it switches on and off at once, with no restart. Your Echo needs to be on the same Wi-Fi as the panel. Alexa sees the brew switches as lights, so it may say "OK" and show them under **Lights**.
- The wallpaper moves only while the clock is showing. With **At night: Dim clock**, the night clock stays still and dark, and with **Screen off** nothing is drawn at all. It's drawn by the panel itself (no pictures), so it's light on the panel and doesn't slow Bluetooth, Wi-Fi or Apple Home. Your choice is kept in the settings backup.

### 🔄 Updating
**Settings → Software update → Install**, or just tap **Ok** when the panel asks. This is a **beta**: it reaches panels with **Beta updates** on first.

<div dir="rtl" lang="ar">

**🇸🇦 بالعربية**

> [!TIP]
> **قهوتك بمؤقت، وعلى Apple Home وAlexa، ونجوم خلف الساعة.** أربعة أشياء جديدة، مع لمسات عربية وأساس أحدث. وما عدا الساعة المرصّعة بالنجوم، كل جديد متوقف أو بعيد عن الطريق حتى تبحث عنه.

### ✨ جديد
- ⏰ **مؤقتات تحضير في كل وصفة.** افتح أي وصفة والمس **المؤقت** في الأعلى: اختر وقتًا من العجلات، وأيام الأسبوع إن شئت، ثم **حفظ**. ضع البن وكوبك على الميزان مسبقًا، فتبدأ الشاشة التحضير بنفسها في ذلك الوقت، دون سؤال "ضع كوبك". لا تختر أيامًا ليحضّر مرة واحدة، أو اختر أيامًا ليتكرر كل أسبوع، وأضف مؤقتات أخرى لأيام وأوقات مختلفة (مثلًا ٦:٣٠ ص من الأحد إلى الخميس، و٨:٠٠ ص الجمعة والسبت). يظهر جرس والوقت القادم في شريط الحالة، والزر يعدّ تنازليًا: **٦:٣٠ ص · بعد ٨ س و٣٠ د**. المسه لترى مؤقتات الوصفة أو تغيّرها أو تحذفها. يعمل مع كل وصفة، ومنها ما تضيفه لاحقًا.
- 🏠 **Apple Home وSiri.** شغّل **Apple Home** من **الإعدادات ← Apple Home و Alexa** فتعرض الشاشة رمزًا: في تطبيق المنزل على الآيفون المس **+** ثم **إضافة ملحق** وامسحه. لا تحتاج إلى جهاز وسيط. ستجد مفتاح **Brew coffee** يحضّر آخر وصفة (أطفئه لإيقاف التحضير)، ومستشعر **Coffee ready** يُفتح حين تجهز قهوتك، ومفتاحًا لكل وصفة مفضلة باسمها. قل **"Hey Siri, turn on Brew coffee"**، أو استخدمها في أتمتة تطبيق المنزل.
- 🔵 **Alexa.** شغّل **Alexa** من الشاشة نفسها وقل **"Alexa, discover devices"** لجهاز Echo على نفس شبكة الواي فاي. يجد **Brew coffee** ووصفاتك المفضلة كأضواء، دون مهارة تثبّتها ولا حساب تربطه: **"Alexa, turn on Brew coffee"**، أو أضفها إلى روتينات Alexa.
- 🌌 **خلفية حيّة خلف الساعة.** حين تنام الشاشة، تظهر ساعة الانتظار الآن في **سماء الليل**: نجوم تتلألأ حول الوقت، وبين حين وآخر يعبر الشاشة شهاب. تفضّل غيرها؟ في **الإعدادات ← خيارات الساعة ← الخلفية** تجد **بخار القهوة** (بخار ناعم يتصاعد)، و**نقاط عائمة** (فقاعات هادئة بالأبيض ولون القهوة والكريمي)، و**قطة** (قطة برتقالية تختلس النظر، ثم تتمشى تحت الساعة وتُسقط كوب القهوة دون قصد)، و**سادة** (سوداء كما كانت). اختيارك يظهر فورًا؛ المس الشاشة للعودة.

### 🛠️ تحسينات
- 🇸🇦 **الساعة تتكلم العربية.** حين تكون الشاشة بالعربية، تعرض ساعة الانتظار اليوم والشهر والتاريخ الهجري والصلاة القادمة بحروف عربية، مرسومة بالنقاط كذلك: **الاثنين ٢ نوفمبر**، **٢٢ جمادى الأولى ١٤٤٨**، **الظهر ١١:٣٧**. والوقت الكبير بالأرقام العربية أيضًا إن اخترتها.
- 📱 **صفحات الجوال بالعربية.** صفحة إعداد الواي فاي وصفحة التحديث تُفتحان بالعربية، من اليمين إلى اليسار، حين تكون الشاشة بالعربية.
- 🔤 **شاشات عربية أكثر ترتيبًا.** الأسماء الإنجليزية، كالوصفات وشبكات الواي فاي، صارت على اليمين مثل النص العربي حولها. عجلات المؤقت بأرقام عربية مع ص / م أولًا، واسم الشبكة وكلمة المرور في شاشة QR على سطرين واضحين، ورسائل حساب xBloom والتحديثات بالعربية أيضًا. وأسماء العلامات في صفحة دبل شوت صارت تظهر كاملة.
- 🏷️ **شعارا Apple Home وAlexa.** يظهر شعار كل منهما بجانب اسمه في **الإعدادات** وفي شاشة **Apple Home و Alexa**، بالعربية والإنجليزية. وليبقى صف الإعدادات مرتبًا، لم يعد يعرض إن كانا مفعّلين؛ تجد ذلك في شاشة Apple Home و Alexa.
- 🎁 **ما الجديد بلغتك.** النافذة التي تظهر بعد التحديث تعرض ما تغيّر بالعربية حين تكون الشاشة بالعربية.

### 🐞 إصلاحات
- مع **العربية · وحدات إنجليزية**، كانت بعض الأوقات والتواريخ تظهر معكوسة (**41:4 ص** بدل 4:41 ص، و**15'03''** بدل ٣ دقائق و١٥ ثانية). صارت تظهر بالترتيب الصحيح.
- كلمات فيها لام وألف ممدودة، مثل **مزامنة الآن**، كانت تظهر بحرفين منفصلين (**ال آن**). صارت تُكتب متصلة كما ينبغي.
- 📶 **تحديثات واي فاي لا تستسلم.** على شبكة ضعيفة أو مزدحمة، كان التحديث قد يتوقف في منتصفه برسالة **انقطع الاتصال. حاول مجددًا**. صارت الشاشة تنتظر اللحظات البطيئة، وإذا انقطع الاتصال تكمل التنزيل من حيث توقف بدل أن يفشل.
- 🔎 **فحص التحديثات يجد جوابًا دائمًا.** كان البحث عن تحديث يفشل أحيانًا برسالة **تعذّر البحث عن تحديثات**، وغالبًا مع تفعيل **تحديثات تجريبية** أو عند وجود أكثر من شاشة على نفس الواي فاي، لأن GitHub يحدّ من عدد مرات السؤال من المنزل الواحد. صارت الشاشة تقرأ ملف تحديث صغيرًا بلا هذا الحد، ولا تعود إلى الطريقة القديمة إلا إذا تعذّر الوصول إليه.

### 🔧 تحت الغطاء
- 🚀 **أساس أحدث.** تعمل الشاشة الآن على أحدث أساس من Espressif: ‏Arduino core 4.0 فوق ESP-IDF 6.1 (المنصة 61.04.00)، مع مكتبة بلوتوث أحدث (NimBLE 2.6.0) وتشفير أحدث لحساب xBloom والتحديثات. كل تحديث يُتحقق منه كما كان، والشاشات على الإصدارات الأقدم تتحدث عبر الواي فاي كالمعتاد.

### 💡 معلومة مفيدة
- حتى ٨ مؤقتات لكل وصفاتك. تحتفظ بأوقاتها بعد إعادة التشغيل أو انقطاع الكهرباء. وإن لم تكن آلة xBloom متصلة عند حلول الوقت، تواصل الشاشة المحاولة ١٥ دقيقة، ثم تخبرك أنها لم تحضّر. المؤقت المتكرر يحضّر في كل يوم ضُبط عليه، فاملأ البن في الليلة السابقة أو احذف المؤقت.
- Apple Home متوقف حتى تشغّله، وتشغيله أو إيقافه يعيد تشغيل الشاشة. لكل شاشة رمزها الخاص، و**إزالة من Apple Home** في الشاشة نفسها تتيح إضافتها إلى منزل آخر.
- التحضير من Apple Home أو Siri يبدأ فور وجود كوب على الميزان. وإن لم يكن هناك كوب، تضيء الشاشة وتطلبه، وتبدأ بعد ثوانٍ من وضعه، وتلغي التحضير بعد دقيقتين.
- لتصلك إشعارات حين تجهز قهوتك: في تطبيق المنزل افتح **Coffee ready**، ثم **الإعدادات ← الحالة والإشعارات** وفعّل **السماح بالإشعارات**.
- اسم الآلة يظهر الآن في تبويب **xBloom** فقط: صفّه القديم في **الإعدادات** صار لـ **Apple Home و Alexa**.
- Alexa متوقفة حتى تشغّلها، وتعمل وتتوقف فورًا دون إعادة تشغيل. يجب أن يكون جهاز Echo على نفس شبكة الواي فاي التي عليها الشاشة. ترى Alexa مفاتيح التحضير كأضواء، فقد تقول "OK" وتعرضها تحت **الأضواء**.
- الخلفية تتحرك فقط أثناء ظهور الساعة. مع **ليلًا: ساعة خافتة** تبقى ساعة الليل ثابتة وداكنة، ومع **إطفاء الشاشة** لا يُرسم شيء. ترسمها الشاشة بنفسها (دون صور)، فهي خفيفة عليها ولا تبطئ البلوتوث أو الواي فاي أو Apple Home. ويُحفظ اختيارك في النسخة الاحتياطية للإعدادات.

### 🔄 التحديث
**الإعدادات ← تحديث البرنامج ← تثبيت**، أو المس **موافق** فقط عندما تسألك الشاشة. هذا إصدار **تجريبي**: يصل أولًا إلى الشاشات التي فُعّلت فيها **تحديثات تجريبية**.

</div>

## 🧪 [4.20.005 beta · build 39](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.20.005-ds.39) · 2026-12-10

<!-- status:v4.20.005-ds.39 -->
> ⏳ **Beta only, for now:** offered to panels with **Beta updates** on. · **تجريبي حاليًا:** يصل فقط إلى الشاشات التي فُعّلت فيها **تحديثات تجريبية**.

> [!TIP]
> **Your coffee on a timer, and on Apple Home and Alexa.** Three new things, plus Arabic polish and a newer foundation. Everything new is off or out of the way until you go looking for it, so your panel looks and works as before.

### ✨ New
- ⏰ **Brew timers on every recipe.** Open any recipe and tap **Timer** at the top: pick a time on the wheels and, if you like, the days of the week, then **Save**. Put the beans in and your cup on the scale beforehand, and the panel starts the brew by itself at that time, with no "Place your cup" question. Pick no days to brew once, or days to repeat every week, and add more timers for other days and times (say 6:30 AM Sun-Thu and 8:00 AM Fri Sat). A bell and the next time sit in the status bar, and the button counts down: **6:30 AM · in 8 h 30 min**. Tap it to see, change or delete a recipe's timers. Works for every recipe, including ones you add later.
- 🏠 **Apple Home and Siri.** Turn on **Apple Home** in **Settings → Apple Home & Alexa** and the panel shows a code: in the Home app on your iPhone tap **+**, **Add Accessory** and scan it. No hub or bridge needed. You get a **Brew coffee** switch that brews your last recipe (turn it off to stop), a **Coffee ready** sensor that opens when your coffee is done, and a switch for each favourite recipe, named after it. Say **"Hey Siri, turn on Brew coffee"**, or use them in your Home automations.
- 🔵 **Alexa.** Turn on **Alexa** on the same screen and say **"Alexa, discover devices"** to an Echo on the same Wi-Fi. It finds **Brew coffee** and your favourite recipes as lights, with no skill to install and no account to link: **"Alexa, turn on Brew coffee"**, or add them to your Alexa routines.

### 🛠️ Improved
- 🇸🇦 **The clock speaks Arabic.** With the panel in Arabic, the idle clock shows the day and month, the Hijri date and the next prayer in Arabic letters, still drawn in dots: **الاثنين ٢ نوفمبر**, **٢٢ جمادى الأولى ١٤٤٨**, **الظهر ١١:٣٧**. The big time uses Arabic digits too when you've chosen them.
- 📱 **Phone pages in Arabic.** The Wi-Fi setup page and the update page open in Arabic, right to left, when the panel is in Arabic.
- 🔤 **Tidier Arabic screens.** English names, like recipes and Wi-Fi networks, now sit on the right like the Arabic around them. The timer wheels use Arabic digits with ص / م first, the network and password on the QR screen sit on two clear lines, and messages from your xBloom account and from updates are in Arabic too. Brand names on the Double Shot page now show in full.
- 🏷️ **Apple Home and Alexa logos.** Their logos now sit next to their names in **Settings** and on the **Apple Home & Alexa** screen, in English and Arabic. To keep the Settings row tidy, it no longer shows whether they're on; that's on the Apple Home & Alexa screen.
- 🎁 **What's new in your language.** The pop-up after an update lists the changes in Arabic when the panel is in Arabic.

### 🐞 Fixed
- With **العربية · وحدات إنجليزية**, some times and dates read backwards (**41:4 ص** for 4:41 AM, **15'03''** for 3 min 15 s). They now read the right way round.
- In Arabic, words with lam and alef madda, like **مزامنة الآن** (Sync now), showed the two letters apart (**ال آن**). They now join as they should.
- 📶 **Wi-Fi updates that don't give up.** On a weak or busy Wi-Fi, an update could stop partway with **Connection lost. Try again**. The panel now waits out slow moments and, if the connection drops, picks the download up where it stopped instead of failing.

### 🔧 Under the hood
- 🚀 **A newer foundation.** The panel now runs on Espressif's latest base: Arduino core 4.0 on ESP-IDF 6.1 (platform 61.04.00), with the newer Bluetooth library (NimBLE 2.6.0) and newer encryption for your xBloom account and updates. Each update download is checked as before, and panels on older versions update over Wi-Fi as usual.

### 💡 Good to know
- Up to 8 timers across all your recipes. They keep their times through a restart or a power cut. If the xBloom isn't connected when a time comes, the panel keeps trying for 15 minutes, then tells you it didn't brew. A repeating timer brews on every day it's set for, so refill the beans the night before or delete the timer.
- Apple Home is off until you turn it on, and turning it on or off restarts the panel. Each panel gets its own code. **Remove from Apple Home** on the same screen lets you add it to a different home.
- A brew from Apple Home or Siri starts as soon as a cup is on the scale. With no cup, the panel lights up and asks for one, starts a few seconds after you put it down, and calls the brew off after 2 minutes.
- For a notification when your coffee is ready: in the Home app, open **Coffee ready**, then **Settings → Status and Notifications** and turn on **Allow Notifications**.
- The machine's name now shows only on the **xBloom** tab: its old row in **Settings** made way for **Apple Home & Alexa**.
- Alexa is off until you turn it on, and it switches on and off at once, with no restart. Your Echo needs to be on the same Wi-Fi as the panel. Alexa sees the brew switches as lights, so it may say "OK" and show them under **Lights**.

### 🔄 Updating
**Settings → Software update → Install**, or just tap **Ok** when the panel asks. This is a **beta**: it reaches panels with **Beta updates** on first.

<div dir="rtl" lang="ar">

**🇸🇦 بالعربية**

> [!TIP]
> **قهوتك بمؤقت، وعلى Apple Home وAlexa.** ثلاثة أشياء جديدة، مع لمسات عربية وأساس أحدث. كل جديد متوقف أو بعيد عن الطريق حتى تبحث عنه، فتبدو شاشتك وتعمل كما كانت.

### ✨ جديد
- ⏰ **مؤقتات تحضير في كل وصفة.** افتح أي وصفة والمس **المؤقت** في الأعلى: اختر وقتًا من العجلات، وأيام الأسبوع إن شئت، ثم **حفظ**. ضع البن وكوبك على الميزان مسبقًا، فتبدأ الشاشة التحضير بنفسها في ذلك الوقت، دون سؤال "ضع كوبك". لا تختر أيامًا ليحضّر مرة واحدة، أو اختر أيامًا ليتكرر كل أسبوع، وأضف مؤقتات أخرى لأيام وأوقات مختلفة (مثلًا ٦:٣٠ ص من الأحد إلى الخميس، و٨:٠٠ ص الجمعة والسبت). يظهر جرس والوقت القادم في شريط الحالة، والزر يعدّ تنازليًا: **٦:٣٠ ص · بعد ٨ س و٣٠ د**. المسه لترى مؤقتات الوصفة أو تغيّرها أو تحذفها. يعمل مع كل وصفة، ومنها ما تضيفه لاحقًا.
- 🏠 **Apple Home وSiri.** شغّل **Apple Home** من **الإعدادات ← Apple Home و Alexa** فتعرض الشاشة رمزًا: في تطبيق المنزل على الآيفون المس **+** ثم **إضافة ملحق** وامسحه. لا تحتاج إلى جهاز وسيط. ستجد مفتاح **Brew coffee** يحضّر آخر وصفة (أطفئه لإيقاف التحضير)، ومستشعر **Coffee ready** يُفتح حين تجهز قهوتك، ومفتاحًا لكل وصفة مفضلة باسمها. قل **"Hey Siri, turn on Brew coffee"**، أو استخدمها في أتمتة تطبيق المنزل.
- 🔵 **Alexa.** شغّل **Alexa** من الشاشة نفسها وقل **"Alexa, discover devices"** لجهاز Echo على نفس شبكة الواي فاي. يجد **Brew coffee** ووصفاتك المفضلة كأضواء، دون مهارة تثبّتها ولا حساب تربطه: **"Alexa, turn on Brew coffee"**، أو أضفها إلى روتينات Alexa.

### 🛠️ تحسينات
- 🇸🇦 **الساعة تتكلم العربية.** حين تكون الشاشة بالعربية، تعرض ساعة الانتظار اليوم والشهر والتاريخ الهجري والصلاة القادمة بحروف عربية، مرسومة بالنقاط كذلك: **الاثنين ٢ نوفمبر**، **٢٢ جمادى الأولى ١٤٤٨**، **الظهر ١١:٣٧**. والوقت الكبير بالأرقام العربية أيضًا إن اخترتها.
- 📱 **صفحات الجوال بالعربية.** صفحة إعداد الواي فاي وصفحة التحديث تُفتحان بالعربية، من اليمين إلى اليسار، حين تكون الشاشة بالعربية.
- 🔤 **شاشات عربية أكثر ترتيبًا.** الأسماء الإنجليزية، كالوصفات وشبكات الواي فاي، صارت على اليمين مثل النص العربي حولها. عجلات المؤقت بأرقام عربية مع ص / م أولًا، واسم الشبكة وكلمة المرور في شاشة QR على سطرين واضحين، ورسائل حساب xBloom والتحديثات بالعربية أيضًا. وأسماء العلامات في صفحة دبل شوت صارت تظهر كاملة.
- 🏷️ **شعارا Apple Home وAlexa.** يظهر شعار كل منهما بجانب اسمه في **الإعدادات** وفي شاشة **Apple Home و Alexa**، بالعربية والإنجليزية. وليبقى صف الإعدادات مرتبًا، لم يعد يعرض إن كانا مفعّلين؛ تجد ذلك في شاشة Apple Home و Alexa.
- 🎁 **ما الجديد بلغتك.** النافذة التي تظهر بعد التحديث تعرض ما تغيّر بالعربية حين تكون الشاشة بالعربية.

### 🐞 إصلاحات
- مع **العربية · وحدات إنجليزية**، كانت بعض الأوقات والتواريخ تظهر معكوسة (**41:4 ص** بدل 4:41 ص، و**15'03''** بدل ٣ دقائق و١٥ ثانية). صارت تظهر بالترتيب الصحيح.
- كلمات فيها لام وألف ممدودة، مثل **مزامنة الآن**، كانت تظهر بحرفين منفصلين (**ال آن**). صارت تُكتب متصلة كما ينبغي.
- 📶 **تحديثات واي فاي لا تستسلم.** على شبكة ضعيفة أو مزدحمة، كان التحديث قد يتوقف في منتصفه برسالة **انقطع الاتصال. حاول مجددًا**. صارت الشاشة تنتظر اللحظات البطيئة، وإذا انقطع الاتصال تكمل التنزيل من حيث توقف بدل أن يفشل.

### 🔧 تحت الغطاء
- 🚀 **أساس أحدث.** تعمل الشاشة الآن على أحدث أساس من Espressif: ‏Arduino core 4.0 فوق ESP-IDF 6.1 (المنصة 61.04.00)، مع مكتبة بلوتوث أحدث (NimBLE 2.6.0) وتشفير أحدث لحساب xBloom والتحديثات. كل تحديث يُتحقق منه كما كان، والشاشات على الإصدارات الأقدم تتحدث عبر الواي فاي كالمعتاد.

### 💡 معلومة مفيدة
- حتى ٨ مؤقتات لكل وصفاتك. تحتفظ بأوقاتها بعد إعادة التشغيل أو انقطاع الكهرباء. وإن لم تكن آلة xBloom متصلة عند حلول الوقت، تواصل الشاشة المحاولة ١٥ دقيقة، ثم تخبرك أنها لم تحضّر. المؤقت المتكرر يحضّر في كل يوم ضُبط عليه، فاملأ البن في الليلة السابقة أو احذف المؤقت.
- Apple Home متوقف حتى تشغّله، وتشغيله أو إيقافه يعيد تشغيل الشاشة. لكل شاشة رمزها الخاص، و**إزالة من Apple Home** في الشاشة نفسها تتيح إضافتها إلى منزل آخر.
- التحضير من Apple Home أو Siri يبدأ فور وجود كوب على الميزان. وإن لم يكن هناك كوب، تضيء الشاشة وتطلبه، وتبدأ بعد ثوانٍ من وضعه، وتلغي التحضير بعد دقيقتين.
- لتصلك إشعارات حين تجهز قهوتك: في تطبيق المنزل افتح **Coffee ready**، ثم **الإعدادات ← الحالة والإشعارات** وفعّل **السماح بالإشعارات**.
- اسم الآلة يظهر الآن في تبويب **xBloom** فقط: صفّه القديم في **الإعدادات** صار لـ **Apple Home و Alexa**.
- Alexa متوقفة حتى تشغّلها، وتعمل وتتوقف فورًا دون إعادة تشغيل. يجب أن يكون جهاز Echo على نفس شبكة الواي فاي التي عليها الشاشة. ترى Alexa مفاتيح التحضير كأضواء، فقد تقول "OK" وتعرضها تحت **الأضواء**.

### 🔄 التحديث
**الإعدادات ← تحديث البرنامج ← تثبيت**، أو المس **موافق** فقط عندما تسألك الشاشة. هذا إصدار **تجريبي**: يصل أولًا إلى الشاشات التي فُعّلت فيها **تحديثات تجريبية**.

</div>

## 🧪 [4.20.004 beta · build 38](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.20.004-ds.38) · 2026-12-09

<!-- status:v4.20.004-ds.38 -->
> ⏳ **Beta only, for now:** offered to panels with **Beta updates** on. · **تجريبي حاليًا:** يصل فقط إلى الشاشات التي فُعّلت فيها **تحديثات تجريبية**.

> [!TIP]
> **Your coffee on a timer, and on Apple Home and Alexa.** Three new things, plus Arabic polish and a newer foundation. Everything new is off or out of the way until you go looking for it, so your panel looks and works as before.

### ✨ New
- ⏰ **Brew timers on every recipe.** Open any recipe and tap **Timer** at the top: pick a time on the wheels and, if you like, the days of the week, then **Save**. Put the beans in and your cup on the scale beforehand, and the panel starts the brew by itself at that time, with no "Place your cup" question. Pick no days to brew once, or days to repeat every week, and add more timers for other days and times (say 6:30 AM Sun-Thu and 8:00 AM Fri Sat). A bell and the next time sit in the status bar, and the button counts down: **6:30 AM · in 8 h 30 min**. Tap it to see, change or delete a recipe's timers. Works for every recipe, including ones you add later.
- 🏠 **Apple Home and Siri.** Turn on **Apple Home** in **Settings → Apple Home & Alexa** and the panel shows a code: in the Home app on your iPhone tap **+**, **Add Accessory** and scan it. No hub or bridge needed. You get a **Brew coffee** switch that brews your last recipe (turn it off to stop), a **Coffee ready** sensor that opens when your coffee is done, and a switch for each favourite recipe, named after it. Say **"Hey Siri, turn on Brew coffee"**, or use them in your Home automations.
- 🔵 **Alexa.** Turn on **Alexa** on the same screen and say **"Alexa, discover devices"** to an Echo on the same Wi-Fi. It finds **Brew coffee** and your favourite recipes as lights, with no skill to install and no account to link: **"Alexa, turn on Brew coffee"**, or add them to your Alexa routines.

### 🛠️ Improved
- 🇸🇦 **The clock speaks Arabic.** With the panel in Arabic, the idle clock shows the day and month, the Hijri date and the next prayer in Arabic letters, still drawn in dots: **الاثنين ٢ نوفمبر**, **٢٢ جمادى الأولى ١٤٤٨**, **الظهر ١١:٣٧**. The big time uses Arabic digits too when you've chosen them.
- 📱 **Phone pages in Arabic.** The Wi-Fi setup page and the update page open in Arabic, right to left, when the panel is in Arabic.
- 🔤 **Tidier Arabic screens.** English names, like recipes and Wi-Fi networks, now sit on the right like the Arabic around them. The timer wheels use Arabic digits with ص / م first, the network and password on the QR screen sit on two clear lines, and messages from your xBloom account and from updates are in Arabic too. Brand names on the Double Shot page now show in full.
- 🏷️ **Apple Home and Alexa logos.** Their logos now sit next to their names in **Settings** and on the **Apple Home & Alexa** screen, in English and Arabic. To keep the Settings row tidy, it no longer shows whether they're on; that's on the Apple Home & Alexa screen.
- 🎁 **What's new in your language.** The pop-up after an update lists the changes in Arabic when the panel is in Arabic.

### 🐞 Fixed
- With **العربية · وحدات إنجليزية**, some times and dates read backwards (**41:4 ص** for 4:41 AM, **15'03''** for 3 min 15 s). They now read the right way round.
- In Arabic, words with lam and alef madda, like **مزامنة الآن** (Sync now), showed the two letters apart (**ال آن**). They now join as they should.

### 🔧 Under the hood
- 🚀 **A newer foundation.** The panel now runs on Espressif's latest base: Arduino core 4.0 on ESP-IDF 6.1 (platform 61.04.00), with the newer Bluetooth library (NimBLE 2.6.0) and newer encryption for your xBloom account and updates. Each update download is checked as before, and panels on older versions update over Wi-Fi as usual.

### 💡 Good to know
- Up to 8 timers across all your recipes. They keep their times through a restart or a power cut. If the xBloom isn't connected when a time comes, the panel keeps trying for 15 minutes, then tells you it didn't brew. A repeating timer brews on every day it's set for, so refill the beans the night before or delete the timer.
- Apple Home is off until you turn it on, and turning it on or off restarts the panel. Each panel gets its own code. **Remove from Apple Home** on the same screen lets you add it to a different home.
- A brew from Apple Home or Siri starts as soon as a cup is on the scale. With no cup, the panel lights up and asks for one, starts a few seconds after you put it down, and calls the brew off after 2 minutes.
- For a notification when your coffee is ready: in the Home app, open **Coffee ready**, then **Settings → Status and Notifications** and turn on **Allow Notifications**.
- The machine's name now shows only on the **xBloom** tab: its old row in **Settings** made way for **Apple Home & Alexa**.
- Alexa is off until you turn it on, and it switches on and off at once, with no restart. Your Echo needs to be on the same Wi-Fi as the panel. Alexa sees the brew switches as lights, so it may say "OK" and show them under **Lights**.

### 🔄 Updating
**Settings → Software update → Install**, or just tap **Ok** when the panel asks. This is a **beta**: it reaches panels with **Beta updates** on first.

<div dir="rtl" lang="ar">

**🇸🇦 بالعربية**

> [!TIP]
> **قهوتك بمؤقت، وعلى Apple Home وAlexa.** ثلاثة أشياء جديدة، مع لمسات عربية وأساس أحدث. كل جديد متوقف أو بعيد عن الطريق حتى تبحث عنه، فتبدو شاشتك وتعمل كما كانت.

### ✨ جديد
- ⏰ **مؤقتات تحضير في كل وصفة.** افتح أي وصفة والمس **المؤقت** في الأعلى: اختر وقتًا من العجلات، وأيام الأسبوع إن شئت، ثم **حفظ**. ضع البن وكوبك على الميزان مسبقًا، فتبدأ الشاشة التحضير بنفسها في ذلك الوقت، دون سؤال "ضع كوبك". لا تختر أيامًا ليحضّر مرة واحدة، أو اختر أيامًا ليتكرر كل أسبوع، وأضف مؤقتات أخرى لأيام وأوقات مختلفة (مثلًا ٦:٣٠ ص من الأحد إلى الخميس، و٨:٠٠ ص الجمعة والسبت). يظهر جرس والوقت القادم في شريط الحالة، والزر يعدّ تنازليًا: **٦:٣٠ ص · بعد ٨ س و٣٠ د**. المسه لترى مؤقتات الوصفة أو تغيّرها أو تحذفها. يعمل مع كل وصفة، ومنها ما تضيفه لاحقًا.
- 🏠 **Apple Home وSiri.** شغّل **Apple Home** من **الإعدادات ← Apple Home و Alexa** فتعرض الشاشة رمزًا: في تطبيق المنزل على الآيفون المس **+** ثم **إضافة ملحق** وامسحه. لا تحتاج إلى جهاز وسيط. ستجد مفتاح **Brew coffee** يحضّر آخر وصفة (أطفئه لإيقاف التحضير)، ومستشعر **Coffee ready** يُفتح حين تجهز قهوتك، ومفتاحًا لكل وصفة مفضلة باسمها. قل **"Hey Siri, turn on Brew coffee"**، أو استخدمها في أتمتة تطبيق المنزل.
- 🔵 **Alexa.** شغّل **Alexa** من الشاشة نفسها وقل **"Alexa, discover devices"** لجهاز Echo على نفس شبكة الواي فاي. يجد **Brew coffee** ووصفاتك المفضلة كأضواء، دون مهارة تثبّتها ولا حساب تربطه: **"Alexa, turn on Brew coffee"**، أو أضفها إلى روتينات Alexa.

### 🛠️ تحسينات
- 🇸🇦 **الساعة تتكلم العربية.** حين تكون الشاشة بالعربية، تعرض ساعة الانتظار اليوم والشهر والتاريخ الهجري والصلاة القادمة بحروف عربية، مرسومة بالنقاط كذلك: **الاثنين ٢ نوفمبر**، **٢٢ جمادى الأولى ١٤٤٨**، **الظهر ١١:٣٧**. والوقت الكبير بالأرقام العربية أيضًا إن اخترتها.
- 📱 **صفحات الجوال بالعربية.** صفحة إعداد الواي فاي وصفحة التحديث تُفتحان بالعربية، من اليمين إلى اليسار، حين تكون الشاشة بالعربية.
- 🔤 **شاشات عربية أكثر ترتيبًا.** الأسماء الإنجليزية، كالوصفات وشبكات الواي فاي، صارت على اليمين مثل النص العربي حولها. عجلات المؤقت بأرقام عربية مع ص / م أولًا، واسم الشبكة وكلمة المرور في شاشة QR على سطرين واضحين، ورسائل حساب xBloom والتحديثات بالعربية أيضًا. وأسماء العلامات في صفحة دبل شوت صارت تظهر كاملة.
- 🏷️ **شعارا Apple Home وAlexa.** يظهر شعار كل منهما بجانب اسمه في **الإعدادات** وفي شاشة **Apple Home و Alexa**، بالعربية والإنجليزية. وليبقى صف الإعدادات مرتبًا، لم يعد يعرض إن كانا مفعّلين؛ تجد ذلك في شاشة Apple Home و Alexa.
- 🎁 **ما الجديد بلغتك.** النافذة التي تظهر بعد التحديث تعرض ما تغيّر بالعربية حين تكون الشاشة بالعربية.

### 🐞 إصلاحات
- مع **العربية · وحدات إنجليزية**، كانت بعض الأوقات والتواريخ تظهر معكوسة (**41:4 ص** بدل 4:41 ص، و**15'03''** بدل ٣ دقائق و١٥ ثانية). صارت تظهر بالترتيب الصحيح.
- كلمات فيها لام وألف ممدودة، مثل **مزامنة الآن**، كانت تظهر بحرفين منفصلين (**ال آن**). صارت تُكتب متصلة كما ينبغي.

### 🔧 تحت الغطاء
- 🚀 **أساس أحدث.** تعمل الشاشة الآن على أحدث أساس من Espressif: ‏Arduino core 4.0 فوق ESP-IDF 6.1 (المنصة 61.04.00)، مع مكتبة بلوتوث أحدث (NimBLE 2.6.0) وتشفير أحدث لحساب xBloom والتحديثات. كل تحديث يُتحقق منه كما كان، والشاشات على الإصدارات الأقدم تتحدث عبر الواي فاي كالمعتاد.

### 💡 معلومة مفيدة
- حتى ٨ مؤقتات لكل وصفاتك. تحتفظ بأوقاتها بعد إعادة التشغيل أو انقطاع الكهرباء. وإن لم تكن آلة xBloom متصلة عند حلول الوقت، تواصل الشاشة المحاولة ١٥ دقيقة، ثم تخبرك أنها لم تحضّر. المؤقت المتكرر يحضّر في كل يوم ضُبط عليه، فاملأ البن في الليلة السابقة أو احذف المؤقت.
- Apple Home متوقف حتى تشغّله، وتشغيله أو إيقافه يعيد تشغيل الشاشة. لكل شاشة رمزها الخاص، و**إزالة من Apple Home** في الشاشة نفسها تتيح إضافتها إلى منزل آخر.
- التحضير من Apple Home أو Siri يبدأ فور وجود كوب على الميزان. وإن لم يكن هناك كوب، تضيء الشاشة وتطلبه، وتبدأ بعد ثوانٍ من وضعه، وتلغي التحضير بعد دقيقتين.
- لتصلك إشعارات حين تجهز قهوتك: في تطبيق المنزل افتح **Coffee ready**، ثم **الإعدادات ← الحالة والإشعارات** وفعّل **السماح بالإشعارات**.
- اسم الآلة يظهر الآن في تبويب **xBloom** فقط: صفّه القديم في **الإعدادات** صار لـ **Apple Home و Alexa**.
- Alexa متوقفة حتى تشغّلها، وتعمل وتتوقف فورًا دون إعادة تشغيل. يجب أن يكون جهاز Echo على نفس شبكة الواي فاي التي عليها الشاشة. ترى Alexa مفاتيح التحضير كأضواء، فقد تقول "OK" وتعرضها تحت **الأضواء**.

### 🔄 التحديث
**الإعدادات ← تحديث البرنامج ← تثبيت**، أو المس **موافق** فقط عندما تسألك الشاشة. هذا إصدار **تجريبي**: يصل أولًا إلى الشاشات التي فُعّلت فيها **تحديثات تجريبية**.

</div>

## 🧪 [4.20.003 beta · build 35](https://github.com/2B-4G10/Xbloom-Panel/releases/tag/v4.20.003-ds.35) · 2026-12-07

<!-- status:v4.20.003-ds.35 -->
> ✅ **Now stable:** promoted on 2026-12-09, so every panel gets it. Its notes are in the [changelog](CHANGELOG.md). · **صار مستقرًا:** في 2026-12-09، فيصل إلى كل الشاشات. ملاحظاته في [سجل التغييرات](CHANGELOG.md).

> [!TIP]
> **Five new things to try.** Everything new is off or out of the way until you go looking for it, so your panel looks and works as before.

### ✨ New
- 📜 **Brew history, with Brew again.** **Recipes → History** keeps your last 30 brews: when, how many grams, how much water and how long it took. Tap **Brew again** and the recipe loads straight onto the machine, then asks for your cup as usual.
- 📱 **Set up Wi-Fi from your phone.** **Settings → Wi-Fi → Set up from your phone** shows two QR codes. Scan the first to join the panel's own Wi-Fi, then the second (or just wait, most phones open it by themselves) to pick your home network and type its password on your phone instead of the small screen. The panel's Wi-Fi gets a new password every time and closes by itself once you're connected.
- 🌙 **A gentler clock at night.** **Settings → Clock options → At night** (11 PM to 6 AM): keep the clock as by day, **dim it** right down for a dark bedroom or kitchen, or turn the screen off.
- 🕌 **Hijri date and prayer times on the clock.** Also in **Clock options**: show the Umm al-Qura Hijri date and the next prayer under the idle clock. Pick your city from 21 across Saudi Arabia; the screen also lists all of today's prayer times.
- ☁️ **Back up your settings to xBloom.** **Settings → xBloom account → Back up** saves your screen, clock, prayer city, language and update choices. **Restore** brings them back, and a new or reset panel signed in to the same account offers to restore them by itself.

### 💡 Good to know
- The backup lives in your xBloom account as a recipe called **xBloom Panel settings**. The panel hides it; the xBloom app shows it in your recipes. Please don't brew or delete it there.
- Prayer times follow the Umm al-Qura method used across Saudi Arabia (Fajr at 18.5°, Isha 90 minutes after Maghrib, 120 in Ramadan).
- If you had **Off at night** on, nothing changes: it's now **At night → Screen off**.

### 🔄 Updating
**Settings → Software update → Install**, or just tap **Ok** when the panel asks. This is a **beta**: it reaches panels with **Beta updates** on first.

<div dir="rtl" lang="ar">

**🇸🇦 بالعربية**

> [!TIP]
> **خمسة أشياء جديدة لتجربتها.** كل جديد متوقف أو بعيد عن الطريق حتى تبحث عنه، فتبدو شاشتك وتعمل كما كانت.

### ✨ جديد
- 📜 **سجل التحضير، مع حضّرها مجددًا.** **الوصفات ← السجل** يحفظ آخر ٣٠ تحضيرًا: متى، وكم غرامًا، وكم ماءً، وكم استغرق. المس **حضّرها مجددًا** فتُحمَّل الوصفة مباشرة على الآلة، ثم تسألك عن كوبك كالمعتاد.
- 📱 **إعداد الواي فاي من جوالك.** **الإعدادات ← الواي فاي ← الإعداد من جوالك** تعرض رمزي QR. امسح الأول للاتصال بشبكة الشاشة الخاصة، ثم الثاني (أو انتظر فقط، فمعظم الجوالات تفتحه بنفسها) لتختار شبكة بيتك وتكتب كلمة مرورها في جوالك بدل الشاشة الصغيرة. شبكة الشاشة تأخذ كلمة مرور جديدة كل مرة، وتُغلق بنفسها بعد اتصالك.
- 🌙 **ساعة ألطف ليلًا.** **الإعدادات ← خيارات الساعة ← ليلًا** (من ١١ م إلى ٦ ص): أبقِ الساعة كالنهار، أو **اجعلها خافتة** جدًا لغرفة نوم أو مطبخ مظلم، أو أطفئ الشاشة.
- 🕌 **التاريخ الهجري ومواقيت الصلاة على الساعة.** في **خيارات الساعة** أيضًا: اعرض التاريخ الهجري بتقويم أم القرى والصلاة القادمة تحت ساعة الانتظار. اختر مدينتك من ٢١ مدينة في أنحاء السعودية، والشاشة تعرض أيضًا كل مواقيت صلاة اليوم.
- ☁️ **انسخ إعداداتك احتياطيًا في xBloom.** **الإعدادات ← حساب xBloom ← نسخ احتياطي** يحفظ خيارات الشاشة والساعة ومدينة الصلاة واللغة والتحديث. و**استعادة** يعيدها، والشاشة الجديدة أو المعاد ضبطها المسجّلة بالحساب نفسه تعرض استعادتها بنفسها.

### 💡 معلومة مفيدة
- النسخة الاحتياطية محفوظة في حساب xBloom كوصفة اسمها **xBloom Panel settings**. الشاشة تخفيها، وتطبيق xBloom يعرضها بين وصفاتك. من فضلك لا تحضّرها ولا تحذفها هناك.
- مواقيت الصلاة تتبع طريقة أم القرى المعتمدة في السعودية (الفجر عند ١٨٫٥°، والعشاء بعد المغرب بـ٩٠ دقيقة، و١٢٠ في رمضان).
- إن كان **الإطفاء ليلًا** مفعّلًا لديك، فلا شيء يتغير: صار اسمه **ليلًا ← إطفاء الشاشة**.

### 🔄 التحديث
**الإعدادات ← تحديث البرنامج ← تثبيت**، أو المس **موافق** فقط عندما تسألك الشاشة. هذا إصدار **تجريبي**: يصل أولًا إلى الشاشات التي فُعّلت فيها **تحديثات تجريبية**.

</div>

