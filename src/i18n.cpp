// UI translations. Each English string used on screen maps to its Arabic text.
// Format strings keep the same printf specifiers, in the same order. Numbers are written
// with Western digits: localize() turns them into Arabic ones when chosen, in the order
// LVGL needs (a "١٠" typed here would show as "٠١").
#include "i18n.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>

namespace i18n {
namespace {

struct Entry {
  const char *en, *ar;
};

// clang-format off
Entry table[] = {
  // Home
  {"No favorites yet", "لا توجد وصفات مفضلة بعد"},
  {"Connecting", "جارٍ الاتصال"},
  {"Connected", "متصل"},
  {"Searching", "جارٍ البحث"},
  {"Starting", "جارٍ البدء"},
  {"Grinder", "المطحنة"},
  {"Brewer", "المحضّر"},
  {"Scale", "الميزان"},
  {"Favorite Recipes", "الوصفات المفضلة"},
  {"xBloom", "xBloom"},
  {"Recipes", "الوصفات"},
  {"Settings", "الإعدادات"},
  {"Double Shot", "دبل شوت"},

  // Recipes
  {"My Recipes", "وصفاتي"},
  {"+  New", "+  جديدة"},
  {"Created", "من إنشائي"},
  {"Shared", "مُشاركة"},
  {"Starter", "الافتراضية"},
  {"Not saved to account", "غير محفوظة في الحساب"},
  {"Recipes saved from share links appear here.", "الوصفات المحفوظة من روابط المشاركة تظهر هنا."},
  {"Sign in under Settings to bring in your recipes.", "سجّل الدخول من الإعدادات لجلب وصفاتك."},
  {"1:%g-%.0fml   |   %gg   |   %d Pours", "1:%g   |   %.0fml   |   %gg   |   %d صبّات"},

  // Settings
  {"CONNECTION", "الاتصال"},
  {"Wi-Fi", "الواي فاي"},
  {"Software update", "تحديث البرنامج"},
  {"xBloom account", "حساب xBloom"},
  {"Sync now", "مزامنة الآن"},
  {"SCREEN", "الشاشة"},
  {"Clock when idle", "الساعة عند الخمول"},
  {"Sleep after", "إطفاء الشاشة بعد"},
  {"1 min\n3 min\n5 min\n10 min\nNever", "دقيقة\n3 دقائق\n5 دقائق\n10 دقائق\nأبدًا"},
  {"Clock colour", "لون الساعة"},
  {"Brightness", "السطوع"},
  {"What's new in %s \xe2\x9c\xa8", "الجديد في %s \xe2\x9c\xa8"},
  {"Nice!", "رائع!"},
  {"Auto", "تلقائي"},
  {"The panel restarted after a problem", "أُعيد تشغيل الشاشة بعد مشكلة"},
  {"Send a short report so it can be fixed? It holds only the version and where the software stopped: nothing personal.",
   "هل ترسل تقريرًا قصيرًا لإصلاحها؟ فيه الإصدار ومكان توقف البرنامج فقط، ولا شيء شخصي."},
  {"Always send", "أرسل دائمًا"},
  {"Not now", "ليس الآن"},
  {"Send", "إرسال"},
  {"Thanks! The report goes out when the panel is online.", "شكرًا! يُرسل التقرير عند اتصال الشاشة بالإنترنت."},
  {"Beta updates", "تحديثات تجريبية"},
  {"Beta password", "كلمة مرور التجريبي"},
  {"Turn on", "تفعيل"},
  {"Beta updates on", "التحديثات التجريبية مفعّلة"},
  {"Wrong password", "كلمة المرور غير صحيحة"},
  {"%.1f g/s", "%.1f جم/ث"},
  {"Idle clock", "ساعة الانتظار"},
  {"Off\nWhite\nBlue\nBrown", "إيقاف\nأبيض\nأزرق\nبني"},
  {"White\nBlue\nBrown", "أبيض\nأزرق\nبني"},
  {"History", "السجل"},
  {"Settings backup", "نسخة الإعدادات"},
  {"Back up", "نسخ احتياطي"},
  {"Restore", "استعادة"},
  {"Not backed up yet", "لم تُنسخ بعد"},
  {"Saving...", "جارٍ الحفظ..."},
  {"Saved in your account", "محفوظة في حسابك"},
  {"Last backup %d/%d, %s %s", "آخر نسخة %d/%d، %s %s"},
  {"Sign in to your xBloom account first", "سجّل الدخول إلى حساب xBloom أولًا"},
  {"No settings backup in your account", "لا توجد نسخة إعدادات في حسابك"},
  {"Restore settings?", "استعادة الإعدادات؟"},
  {"The panel takes the settings saved in your account, then restarts.", "تأخذ الشاشة الإعدادات المحفوظة في حسابك ثم تعيد التشغيل."},
  {"Restore your settings?", "استعادة إعداداتك؟"},
  {"Your xBloom account has settings backed up from a panel. Use them here? The panel restarts.", "في حساب xBloom إعدادات منسوخة من شاشة. هل تستخدمها هنا؟ ستعيد الشاشة التشغيل."},
  {"Settings backed up to your xBloom account", "نُسخت الإعدادات إلى حساب xBloom"},
  {"Set up from your phone", "الإعداد من جوالك"},
  {"Set up Wi-Fi from your phone", "إعداد Wi-Fi من جوالك"},
  {"Join the panel's Wi-Fi", "اتصل بشبكة الشاشة"},
  {"Scan with your phone's camera.", "امسح الرمز بكاميرا جوالك."},
  {"Open the setup page", "افتح صفحة الإعداد"},
  {"Then pick your network there.", "ثم اختر شبكتك منها."},
  {"Network %s\nPassword %s", "الشبكة %s\nكلمة المرور %s"},
  {"Starting the panel's Wi-Fi...", "جارٍ تشغيل شبكة الشاشة..."},
  {"Connected to %s", "متصل بـ %s"},
  {"Joining %s...", "جارٍ الاتصال بـ %s..."},
  {"Wrong password. Try again on your phone.", "كلمة المرور غير صحيحة. حاول مجددًا من جوالك."},
  {"Network not found. Try again on your phone.", "لم يتم العثور على الشبكة. حاول مجددًا من جوالك."},
  {"Waiting for your phone...", "بانتظار جوالك..."},
  {"Brew again", "حضّرها مجددًا"},
  {"Today %s %s", "اليوم %s %s"},
  {"Yesterday %s %s", "أمس %s %s"},
  {"%s%s%.0f g  |  %.0f ml  |  %s", "%s%s%.0f جم  |  %.0f مل  |  %s"},
  {"Brews you finish on the panel appear here.", "تظهر هنا القهوة التي تحضّرها من الشاشة."},
  {"That recipe is no longer on the panel", "هذه الوصفة لم تعد على الشاشة"},
  {"Clock options", "خيارات الساعة"},
  {"Clock", "الساعة"},
  {"AT NIGHT (11 PM-6 AM)", "ليلًا (11 م - 6 ص)"},
  {"As by day\nDim clock\nScreen off", "كالنهار\nساعة خافتة\nإطفاء الشاشة"},
  {"UNDER THE CLOCK", "أسفل الساعة"},
  {"WALLPAPER", "الخلفية"},
  {"Behind the clock", "خلف الساعة"},
  {"Plain\nSteam\nFloating dots\nNight sky\nCat", "سادة\nبخار القهوة\nنقاط عائمة\nسماء الليل\nقطة"},
  {"Hijri date", "التاريخ الهجري"},
  {"Next prayer", "الصلاة القادمة"},
  {"City", "المدينة"},
  {"TODAY", "اليوم"},
  {"Fajr", "الفجر"},
  {"Sunrise", "الشروق"},
  {"Dhuhr", "الظهر"},
  {"Asr", "العصر"},
  {"Maghrib", "المغرب"},
  {"Isha", "العشاء"},
  {"Umm al-Qura calendar and prayer times", "تقويم أم القرى ومواقيتها"},
  {"Today: waiting for the time (Wi-Fi)", "اليوم: بانتظار الوقت (Wi-Fi)"},
  {"LANGUAGE", "اللغة"},
  {"Language", "اللغة"},
  {"Restarting...", "جارٍ إعادة التشغيل..."},
  {"ABOUT", "حول"},
  {"Machine", "المكينة"},
  {"Not connected", "غير متصل"},
  {"Not signed in", "لم يتم تسجيل الدخول"},
  {"Syncing...", "جارٍ المزامنة..."},
  {"Synced %s", "تمت المزامنة %s"},
  {"not yet", "لم تتم بعد"},
  {"at %d:%02d %s", "الساعة %d:%02d %s"},
  {"AM", "ص"},
  {"PM", "م"},
  {"Off", "إيقاف"},

  // Wi-Fi
  {"Looking for networks...", "جارٍ البحث عن الشبكات..."},
  {"No networks found", "لم يتم العثور على شبكات"},
  {"Secured", "محمية"},
  {"Open", "مفتوحة"},
  {"Choose your network from the list.", "اختر شبكتك من القائمة."},
  {"Connected\n%s", "متصل\n%s"},
  {"Connecting...", "جارٍ الاتصال..."},
  {"Wrong password. Tap the network to try again.", "كلمة المرور غير صحيحة. اضغط على الشبكة للمحاولة مرة أخرى."},
  {"Network not found. Is it in range?", "لم يتم العثور على الشبكة. هل هي ضمن النطاق؟"},
  {"Forget network", "نسيان الشبكة"},
  {"Scan again", "البحث مرة أخرى"},
  {"Scanning...", "جارٍ البحث..."},
  {"Show", "إظهار"},
  {"Hide", "إخفاء"},
  {"Join", "انضمام"},
  {"Join \"%s\"", "الانضمام إلى \"%s\""},
  {"Password", "كلمة المرور"},
  {"Wi-Fi settings", "إعدادات الواي فاي"},
  {"Wrong Wi-Fi password", "كلمة مرور الواي فاي غير صحيحة"},

  // Software update
  {"Connect the panel to Wi-Fi first.", "اربط الشاشة بالواي فاي أولًا."},
  {"On your phone or computer (same Wi-Fi), open:", "من جوالك أو كمبيوترك (على نفس الواي فاي)، افتح:"},
  {"Waiting for the file...", "بانتظار الملف..."},
  {"or  http://%s     then choose the update file.", "أو  http://%s     ثم اختر ملف التحديث."},
  {"Installing... %d%%   Keep the panel powered.", "جارٍ التثبيت... %d%%   أبقِ الشاشة موصولة بالكهرباء."},
  {"Installed. Restarting...", "تم التثبيت. جارٍ إعادة التشغيل..."},
  {"Failed: %s", "فشل: %s"},
  {"Installed version %s", "الإصدار المثبّت %s"},
  {"Checking for updates...", "جارٍ البحث عن تحديثات..."},
  {"You're up to date", "لديك أحدث إصدار"},
  {"Version %s is ready", "الإصدار %s جاهز"},
  {"Couldn't check for updates", "تعذّر البحث عن تحديثات"},
  {"Check again", "تحقّق مجددًا"},
  {"Try again", "حاول مجددًا"},
  {"Install", "تثبيت"},
  {"Update ready", "تحديث جاهز"},
  {"Update available \xe2\x9c\xa8", "تحديث جديد \xe2\x9c\xa8"},
  {"Version %s is ready. Ok installs it now: about a minute, and your recipes and settings stay.",
   "الإصدار %s جاهز. زر موافق يثبّته الآن: دقيقة تقريبًا، وتبقى وصفاتك وإعداداتك."},
  {"Remind me Tomorrow", "ذكّرني غدًا"},
  {"Never Show This Again!", "لا تُظهر هذا مجددًا!"},
  {"Always Update Automatically", "حدّث تلقائيًا دائمًا"},
  {"Ok", "موافق"},
  {"When an update is out", "عند صدور تحديث"},
  {"Ask me\nInstall automatically\nDon't remind me", "اسألني\nثبّت تلقائيًا\nلا تذكّرني"},
  {"Or from your phone or computer (same Wi-Fi), open:", "أو من جوالك أو كمبيوترك (على نفس الواي فاي)، افتح:"},
  {"Can't reach GitHub. Try again", "تعذّر الوصول إلى GitHub. حاول مجددًا"},
  {"The release has no checksum for the update", "لا يوجد رمز تحقق لملف التحديث"},
  {"The download was damaged. Try again", "الملف المنزَّل تالف. حاول مجددًا"},
  {"Connection lost. Try again", "انقطع الاتصال. حاول مجددًا"},
  {"Check for the update first", "ابحث عن التحديث أولًا"},
  {"Not enough space for the update", "لا توجد مساحة كافية للتحديث"},
  {"Download failed (%d). Try again", "فشل التنزيل (%d). حاول مجددًا"},
  {"Update failed", "فشل التحديث"},
  {"Upload interrupted", "انقطع رفع الملف"},
  {"That's the USB-only file. Use the UPDATE-WiFi-or-USB file", "هذا ملف USB فقط. استخدم ملف UPDATE-WiFi-or-USB"},
  {"If an update ever fails to start, the panel goes back to this version by itself.",
   "إذا لم يعمل التحديث، تعود الشاشة إلى هذا الإصدار تلقائيًا."},

  // The phone pages: Wi-Fi setup (on the panel's hotspot) and the update page
  {"Wi-Fi for your panel", "واي فاي للشاشة"},
  {"Pick your home network and type its password. The panel joins it and shows the result.",
   "اختر شبكة منزلك واكتب كلمة مرورها. تتصل بها الشاشة وتعرض النتيجة."},
  {"Network", "الشبكة"},
  {"Other...", "أخرى..."},
  {"Network name", "اسم الشبكة"},
  {"Choose a network.", "اختر شبكة."},
  {"Joining", "جارٍ الاتصال بـ"},
  {"Lost the panel. Try again.", "انقطع الاتصال بالشاشة. حاول مجددًا."},
  {"Connected to", "متصل بـ"},
  {"You can close this page.", "يمكنك إغلاق هذه الصفحة."},
  {"Wrong password. Try again.", "كلمة المرور غير صحيحة. حاول مجددًا."},
  {"Network not found. Try again.", "لم يتم العثور على الشبكة. حاول مجددًا."},
  {"Wi-Fi passwords are 8 to 63 characters.", "كلمة مرور الواي فاي من 8 إلى 63 حرفًا."},
  {"Installed version", "الإصدار المثبّت"},
  {"Choose the update file", "اختر ملف التحديث"},
  {"Install update", "ثبّت التحديث"},
  {"Uploading...", "جارٍ الرفع..."},
  {"Installed. The panel is restarting.", "تم التثبيت. تعيد الشاشة التشغيل."},
  {"Failed", "فشل"},
  {"Connection lost. Try again.", "انقطع الاتصال. حاول مجددًا."},
  {"Open Settings > Software update on the panel first, then reload this page.",
   "افتح الإعدادات > تحديث البرنامج على الشاشة أولًا، ثم أعد تحميل هذه الصفحة."},
  {"Open Settings > Software update on the panel first", "افتح الإعدادات > تحديث البرنامج على الشاشة أولًا"},

  // Double Shot page
  {"Scan a code with your phone to shop online or chat on WhatsApp.", "امسح الرمز بجوالك للتسوق أونلاين أو للتواصل عبر واتساب."},
  {"SHOP BY CATEGORY", "تسوّق حسب الفئة"},
  {"Roasters", "المحامص"},
  {"Grinders", "المطاحن"},
  {"Drip & brew", "أدوات التقطير"},
  {"Espresso tools", "أدوات الإسبريسو"},
  {"Kettles & cups", "الغلايات والأكواب"},
  {"Cleaning", "التنظيف"},
  {"FEATURED BRANDS", "علامات مميزة"},
  {"Shop online", "تسوّق أونلاين"},
  {"WhatsApp", "واتساب"},

  // Brewing a recipe
  {"Place your cup", "ضع كوبك"},
  {"The recipe is loaded on the machine.\nPut your cup on the scale, then start.",
   "تم تحميل الوصفة على المكينة.\nضع كوبك على الميزان، ثم ابدأ."},
  {"Cancel", "إلغاء"},
  {"Brew", "تحضير"},
  {"POURS", "الصبّات"},
  {"START", "ابدأ"},
  {"Pours", "الصبّات"},
  {"Bloom", "البلوم"},
  {"Dose", "الجرعة"},
  {"Grind Size", "درجة الطحن"},
  {"Water", "الماء"},
  {"Time", "الوقت"},
  {"LOADING", "تحميل"},
  {"READY", "جاهز"},
  {"STARTING", "بدء"},
  {"PAUSE", "إيقاف مؤقت"},
  {"RESUME", "استئناف"},
  {"BUSY", "مشغول"},
  {"Not connected to the xBloom", "غير متصل بمكينة xBloom"},
  {"Another recipe is on the machine", "توجد وصفة أخرى على المكينة"},
  {"/ %.0f ml", "من %.0f ml"},
  {"%d pours  |  %.0f ml", "%d صبّات  |  %.0f ml"},
  {"%.0f\xC2\xB0" "C  |  %s  |  %d of %d", "%.0f\xC2\xB0" "C  |  %s  |  %d من %d"},
  {"Pour %d", "الصبّة %d"},
  {"Your coffee", "قهوتك"},
  {"Command failed", "فشل الأمر"},
  {"Enjoy", "بالعافية"},
  {"Paused", "متوقف مؤقتًا"},

  // Cups, grinder, brewer
  {"Espresso", "إسبريسو"},
  {"Moka Pot", "موكا بوت"},
  {"Pourover\nCoffee Maker", "صانعة\nالقهوة بالتقطير"},
  {"French Press", "فرنش برس"},
  {"Cold Brew", "كولد برو"},
  {"Other", "أخرى"},
  {"Tea", "شاي"},
  {"Grind size", "درجة الطحن"},
  {"Level", "المستوى"},
  {"Grinder Speed", "سرعة المطحنة"},
  {"Volume", "الكمية"},
  {"Temperature", "الحرارة"},
  {"Flow rate", "معدل التدفق"},
  {"Centered", "مركزي"},
  {"Circular", "دائري"},
  {"Spiral", "حلزوني"},

  // Recipe editor
  {"Delete", "حذف"},
  {"Untitled", "بدون اسم"},
  {"Saved on the panel. Sign in to save it to your account too.", "حُفظت على الشاشة. سجّل الدخول لحفظها في حسابك أيضًا."},
  {"Edit recipe", "تعديل الوصفة"},
  {"Save", "حفظ"},
  {"Delete recipe?", "حذف الوصفة؟"},
  {"It will also be deleted from your xBloom account.", "ستُحذف من حساب xBloom أيضًا."},
  {"It will be removed from the panel.", "ستُحذف من الشاشة."},
  {"Recipe name", "اسم الوصفة"},
  {"Name", "الاسم"},
  {"Done", "تم"},
  {"Wait after", "الانتظار بعدها"},
  {"Agitate before", "التحريك قبل"},
  {"Agitate after", "التحريك بعد"},
  {"Remove this pour", "حذف هذه الصبّة"},
  {"New recipe", "وصفة جديدة"},

  // xBloom account
  {"%d created  |  %d shared\nLast synced %s%s", "%d من إنشائي  |  %d مُشاركة\nآخر مزامنة %s%s"},
  {"  (syncing...)", "  (جارٍ المزامنة...)"},
  {"Signing in...", "جارٍ تسجيل الدخول..."},
  {"Sign in with your xBloom app email and password to bring your recipes to the panel.  ",
   "سجّل الدخول ببريد وكلمة مرور تطبيق xBloom لجلب وصفاتك إلى الشاشة.  "},
  {"Edits sync both ways.", "التعديلات تتزامن في الاتجاهين."},
  {"Sign in", "تسجيل الدخول"},
  {"Connect to Wi-Fi first (Settings > Wi-Fi)", "اتصل بالواي فاي أولًا (الإعدادات > الواي فاي)"},
  {"Email", "البريد الإلكتروني"},
  {"Next", "التالي"},
  {"xBloom password", "كلمة مرور xBloom"},
  {"Sign out", "تسجيل الخروج"},
  {"Sign out?", "تسجيل الخروج؟"},
  {"Your account's recipes will be removed from the panel. Recipes made on the panel stay.",
   "ستُحذف وصفات حسابك من الشاشة. الوصفات التي أنشأتها على الشاشة ستبقى."},
  {"The panel saves your password so it can sign in again by itself.", "تحفظ الشاشة كلمة المرور لتسجّل الدخول تلقائيًا."},
  {"Saved on the panel, but not to your account: %s", "حُفظت على الشاشة، لكن ليس في حسابك: %s"},
  {"Couldn't delete it from your account: %s", "تعذّر حذفها من حسابك: %s"},
  {"Wrong email or password", "البريد أو كلمة المرور غير صحيحة"},
  {"No Wi-Fi", "لا يوجد اتصال بالواي فاي"},
  {"Connect to Wi-Fi first", "اتصل بالواي فاي أولًا"},
  {"request failed", "فشل الطلب"},
  {"bad reply from xBloom", "رد غير متوقع من xBloom"},
  {"xBloom didn't return a session", "لم يُرجع xBloom جلسة دخول"},
  {"xBloom's session is too long for the panel", "جلسة xBloom أطول مما تتسع له الشاشة"},
  {"encryption failed", "فشل التشفير"},
  {"out of memory", "الذاكرة ممتلئة"},

  // Messages from the machine
  {"No water", "لا يوجد ماء"},
  {"Go to the home screen and retry", "ارجع إلى الشاشة الرئيسية وحاول مرة أخرى"},
  {"Machine not ready", "المكينة غير جاهزة"},
  {"Power-cycle restore incomplete", "لم تكتمل الاستعادة بعد إعادة التشغيل"},
  {"Recipe rejected", "رُفضت الوصفة"},
  {"Machine busy", "المكينة مشغولة"},
  {"Out of water", "نفد الماء"},
  {"No beans", "لا توجد حبوب"},
  {"Dose/water error", "خطأ في الجرعة أو الماء"},
  {"Grinder gear error", "خطأ في ترس المطحنة"},
  {"Grinding", "جارٍ الطحن"},
  {"Brewing", "جارٍ التحضير"},
  {"1-9 pours required", "يلزم من 1 إلى 9 صبّات"},
  {"dose out of range for cup", "الجرعة خارج النطاق لهذا الكوب"},
  {"grind size must be 1-80", "درجة الطحن يجب أن تكون بين 1 و 80"},
  {"grinder rpm must be 60-120", "سرعة المطحنة يجب أن تكون بين 60 و 120"},
  {"pour volume must be 0-240 ml", "كمية الصبّة يجب أن تكون بين 0 و 240 ml"},
  {"temperature must be 20-99 C", "الحرارة يجب أن تكون بين 20 و 99 C"},
  {"bad cup type", "نوع الكوب غير صحيح"},
  {"bad pattern", "نمط الصبّ غير صحيح"},
  {"flow must be 3.0-3.5", "معدل التدفق يجب أن يكون بين 3.0 و 3.5"},
  {"pause must be 0-59 s", "الانتظار يجب أن يكون بين 0 و 59 s"},
  {"no water", "لا يوجد ماء"},
  {"ratio must be 1:5 - 1:25", "النسبة يجب أن تكون بين 1:5 و 1:25"},

  // Brew timers
  {"Timer", "المؤقت"},
  {"Timers", "المؤقتات"},
  {"Brew at a set time", "التحضير في وقت محدد"},
  {"in %ld d %ld h", "بعد %ld ي و%ld س"},
  {"in %ld h %ld min", "بعد %ld س و%ld د"},
  {"in %ld min", "بعد %ld د"},
  {"in under a minute", "خلال أقل من دقيقة"},
  {"Once", "مرة واحدة"},
  {"Every day", "كل يوم"},
  {"Sun-Thu", "الأحد-الخميس"},
  {"Sun", "أحد"},
  {"Mon", "إثنين"},
  {"Tue", "ثلاثاء"},
  {"Wed", "أربعاء"},
  {"Thu", "خميس"},
  {"Fri", "جمعة"},
  {"Sat", "سبت"},
  {"Put the beans in and your cup on the scale beforehand. Pick days to repeat it every week, or none to brew once.",
   "ضع الحبوب وكوبك على الميزان مسبقًا. اختر أيامًا لتكراره كل أسبوع، أو لا تختر شيئًا للتحضير مرة واحدة."},
  {"No timers yet. Add one to have this recipe brew by itself, once or on the days you pick.",
   "لا توجد مؤقتات بعد. أضف مؤقتًا لتُحضَّر هذه الوصفة تلقائيًا، مرة واحدة أو في الأيام التي تختارها."},
  {"Close", "إغلاق"},
  {"+  Add timer", "+  إضافة مؤقت"},
  {"Up to 8 timers: delete one first", "حتى 8 مؤقتات: احذف واحدًا أولًا"},
  {"Brews at %s, %s.", "التحضير الساعة %s، %s."},
  {"The panel needs the time first: connect it to Wi-Fi", "تحتاج الشاشة إلى الوقت أولًا: صِلها بالواي فاي"},
  {"%s didn't brew at %s: the xBloom wasn't connected.", "لم تُحضَّر %s الساعة %s: لم تكن xBloom متصلة."},
  {"%s didn't brew: it's no longer on the panel.", "لم تُحضَّر %s: لم تعد موجودة على الشاشة."},

  // Apple Home
  {"SMART HOME", "المنزل الذكي"},
  {"Apple Home", "Apple Home"},
  {"APPLE HOME", "APPLE HOME"},
  {"Status", "الحالة"},
  {"Starting...", "جارٍ التشغيل..."},
  {"Waiting for Wi-Fi", "بانتظار الواي فاي"},
  {"Ready to add", "جاهزة للإضافة"},
  {"Added", "مُضافة"},
  {"Remove from Apple Home", "إزالة من Apple Home"},
  {"Remove from Apple Home?", "إزالة من Apple Home؟"},
  {"Every home it was added to loses it. Remove the panel in the Home app too, then add it again with the code.",
   "ستُزال من كل منزل أُضيفت إليه. احذف الشاشة من تطبيق المنزل أيضًا، ثم أضفها من جديد بالرمز."},
  {"Remove", "إزالة"},
  {"Apple Home is off", "Apple Home متوقف"},
  {"Removed. Add it again with the code.", "أُزيلت. أضفها من جديد بالرمز."},
  {"In the Home app tap +, then Add Accessory, and scan. You get Brew coffee, Coffee ready and your favorites.",
   "في تطبيق المنزل اضغط + ثم إضافة ملحق، وامسح الرمز. ستجد Brew coffee وCoffee ready ووصفاتك المفضلة."},
  {"Smart Home", "المنزل الذكي"},
  {"Apple Home & Alexa", "Apple Home و Alexa"},
  {"ALEXA", "ALEXA"},
  {"Alexa", "Alexa"},
  {"Now say \"Alexa, discover devices\"", "قل الآن \"Alexa, discover devices\""},
  {"Say \"Alexa, discover devices\" to an Echo on the same Wi-Fi, then \"Alexa, turn on Brew coffee\".",
   "قل \"Alexa, discover devices\" لجهاز Echo على نفس الواي فاي، ثم \"Alexa, turn on Brew coffee\"."},
  {"Turn on Apple Home to see the code for adding the panel to the Home app.",
   "شغّل Apple Home لترى رمز إضافة الشاشة إلى تطبيق المنزل."},
  {"Restarting to turn on Apple Home...", "جارٍ إعادة التشغيل لتشغيل Apple Home..."},
  {"Restarting to turn off Apple Home...", "جارٍ إعادة التشغيل لإيقاف Apple Home..."},
  {"Apple Home: no recipe to brew yet", "Apple Home: لا توجد وصفة لتحضيرها بعد"},
  {"Apple Home: the xBloom isn't connected", "Apple Home: مكينة xBloom غير متصلة"},
  {"Apple Home: the machine is busy", "Apple Home: المكينة مشغولة"},
  {"Place your cup: the brew starts by itself", "ضع كوبك: يبدأ التحضير تلقائيًا"},
  {"No cup on the scale, so the brew was called off", "لا يوجد كوب على الميزان، فأُلغي التحضير"},
};
// clang-format on

constexpr size_t N = sizeof table / sizeof table[0];
Lang cur = Lang::EN;
bool ar_units = false;
bool sorted = false;

bool less(const Entry &a, const Entry &b) { return strcmp(a.en, b.en) < 0; }

}  // namespace

void set_lang(Lang l) {
  cur = l;
  if (!sorted) {
    std::sort(table, table + N, less);
    sorted = true;
  }
}

Lang lang() { return cur; }
void set_arabic_units(bool on) { ar_units = on; }
bool arabic_units() { return cur == Lang::AR && ar_units; }

const char *tr(const char *en) {
  if (cur == Lang::EN || !en || !*en || !sorted) return en;
  const Entry key{en, nullptr};
  const Entry *e = std::lower_bound(table, table + N, key, less);
  if (e != table + N && strcmp(e->en, en) == 0) return e->ar;
#ifdef UI_SIM
  // Desktop sim: name English text that has no Arabic yet (user data shows up too).
  for (const char *p = en; p[0] && p[1]; ++p)
    if (((p[0] | 32) >= 'a' && (p[0] | 32) <= 'z') && ((p[1] | 32) >= 'a' && (p[1] | 32) <= 'z')) {
      fprintf(stderr, "untranslated: %s\n", en);
      break;
    }
#endif
  return en;
}

namespace {
struct Unit {
  const char *en, *ar;
  bool spaced;  // a space between the number and the Arabic unit
};
// Longest first, so "ml/s" wins over "ml" and "min" over "m".
const Unit units[] = {
    {"ml/s", "مل/ث", true}, {"RPM", "دورة/د", true}, {"min", "د", true}, {"ml", "مل", true},
    {"oz", "أونصة", true},  {"°C", "°م", false},     {"g", "جم", true},   {"s", "ث", true},
};

bool is_alpha(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
}  // namespace

namespace {
enum Dir { NONE, LTR, RTL };

// The direction of the strong letter at p (Latin or Arabic), or NONE.
// U+202E. LVGL's bidi pass counts it as a right-to-left letter, and draws nothing for it.
const char *const RLO = "\xE2\x80\xAE";

Dir strong(const char *p) {
  const uint8_t c = (uint8_t)*p;
  if ((c | 32) >= 'a' && (c | 32) <= 'z') return LTR;
  if (c >= 0xD8 && c <= 0xDB) return RTL;  // U+0600-06FF, Arabic letters and digits
  if (!strncmp(p, RLO, 3)) return RTL;     // LVGL takes it for an Arabic letter
  return NONE;
}

// Western digits in Arabic text, which ui.cpp lays out right to left (any text with
// Arabic in it). LVGL's bidi pass (lv_bidi.c) needs three things done for it here:
//  - A number in a right-to-left run comes out with its groups around ":", "/", "-" and
//    "'" reversed ("4:41 ص" read "41:4 ص"), so there the groups are written back to front.
//  - Whatever comes before a line's first letter ("1:17  |  200" in "1:17  |  200ml ...")
//    is reversed as one right-to-left piece, mixing up the numbers in it. Such a line
//    starts with an invisible right-to-left mark (RLO), so the numbers keep their runs.
//  - Left-to-right pieces between separators ("200ml  |  15g") would join into one run
//    and read left to right as a whole. A mark after each "|" and "·" keeps them apart,
//    so the pieces follow each other right to left, like the Arabic around them.
const char *western_digits(const char *in, char *buf, size_t n) {
  bool arabic = false;
  for (const char *p = in; *p && !arabic; ++p) arabic = strong(p) == RTL;
  if (!arabic) return in;  // a left-to-right label: nothing to do
  const char *seps = ":/-'";
  size_t o = 0;
  auto put = [&](const char *t, size_t l) {
    if (o + l + 1 >= n) return false;
    memcpy(buf + o, t, l);
    o += l;
    return true;
  };
  Dir prev = NONE;  // the last strong letter on this line
  bool line_start = true;
  for (const char *p = in; *p;) {
    if (line_start) {
      line_start = false;
      const char *q = p;
      while (*q && *q != '\n' && strong(q) == NONE) ++q;
      if (q != p && !put(RLO, 3)) return in;  // the line opens with a number or a sign
      if (q != p) prev = RTL;
    }
    const bool digit = *p >= '0' && *p <= '9';
    if (!digit) {
      if (*p == '\n') {
        prev = NONE;
        line_start = true;
      }
      const Dir d = strong(p);
      if (d != NONE) prev = d;
      const bool sep = *p == '|' || !strncmp(p, "\xC2\xB7", 2);  // "|" or "·"
      const size_t l = !strncmp(p, "\xC2\xB7", 2) ? 2 : 1;
      // LVGL counts "·" as a left-to-right letter: after Latin text it would join that
      // text's run and be drawn on the wrong side of it ("Alexa · متصل").
      if (l == 2 && prev == LTR && !put(RLO, 3)) return in;
      if (!put(p, l)) return in;
      p += l;
      if (sep && *p) {
        if (!put(RLO, 3)) return in;
        prev = RTL;
      }
      continue;
    }
    // A number: groups of digits (with . and ,) joined by single separators
    const char *start = p, *q = p;
    int groups = 1;
    for (;;) {
      while ((*q >= '0' && *q <= '9') || ((*q == '.' || *q == ',') && q[1] >= '0' && q[1] <= '9')) ++q;
      if (*q && strchr(seps, *q) && q[1] >= '0' && q[1] <= '9') {
        ++q;
        ++groups;
      } else {
        break;
      }
    }
    Dir next = NONE;
    for (const char *r = q; *r && *r != '\n' && next == NONE; ++r) {
      if ((*r == '|' || !strncmp(r, "\xC2\xB7", 2)) && r[*r == '|' ? 1 : 2]) next = RTL;  // the mark after it
      else next = strong(r);
    }
    // Inside a left-to-right run the number stays in it; otherwise it starts a run of the
    // next letter's direction, or right to left when no letter follows.
    const Dir run = prev == LTR ? LTR : next != NONE ? next : RTL;
    const size_t len = q - start;
    if (o + len + 1 >= n) return in;
    // Minute and second marks after a time (03'15''): in a right-to-left run they are
    // written first so they are drawn after the number, as in 03'15''.
    size_t marks = 0;
    while (q[marks] == '\'') ++marks;
    if (run == RTL && marks) {
      if (!put(q, marks)) return in;
      if (o + len + 1 >= n) return in;
      q += marks;
    }
    if (run == RTL && groups > 1) {
      // Write the groups last first, each separator between the same two groups.
      const char *end = start + len;
      while (end > start) {
        const char *g = end;
        while (g > start && !strchr(seps, g[-1])) --g;
        memcpy(buf + o, g, end - g);
        o += end - g;
        if (g > start) buf[o++] = g[-1];
        end = g > start ? g - 1 : start;
      }
    } else {
      memcpy(buf + o, start, len);
      o += len;
    }
    p = q;
  }
  buf[o] = 0;
  return buf;
}
}  // namespace

const char *localize(const char *in, char *buf, size_t n) {
  if (cur == Lang::AR && !ar_units && in && *in && n >= 8) return western_digits(in, buf, n);
  if (!arabic_units() || !in || !*in || n < 8) return in;
  // Text that keeps its Western digits (an address, a version, a phone number, or Latin
  // words) still needs them placed for right-to-left reading.
  auto as_is = [&]() { return western_digits(in, buf, n); };
  for (const char *p = in; *p;) {  // a number with two dots: an address or a version number
    int dots = 0;
    while ((*p >= '0' && *p <= '9') || (*p == '.' && p[1] >= '0' && p[1] <= '9')) dots += *p++ == '.';
    if (dots > 1) return as_is();
    if (*p) ++p;
  }
  if (in[0] == '+') return as_is();  // a phone number
  size_t o = 0;
  auto put = [&](const char *t) {
    const size_t l = strlen(t);
    if (o + l + 1 >= n) return false;
    memcpy(buf + o, t, l);
    o += l;
    return true;
  };
  bool after_digit = false;
  for (const char *p = in; *p;) {
    const char c = *p;
    if (c >= '0' && c <= '9') {
      // A number such as "9:25" or "88.4". LVGL's bidi pass treats Arabic-Indic digits
      // as right-to-left letters and reverses the whole number when drawing, so the
      // number is written here back to front and comes out in the right order.
      const char *tok[48];
      int k = 0;
      const char *q = p;
      while (k < 48) {
        if (*q >= '0' && *q <= '9') {
          static const char *const digit[10] = {"\xD9\xA0", "\xD9\xA1", "\xD9\xA2", "\xD9\xA3", "\xD9\xA4",
                                                "\xD9\xA5", "\xD9\xA6", "\xD9\xA7", "\xD9\xA8", "\xD9\xA9"};
          tok[k++] = digit[*q++ - '0'];
        } else if (q[1] >= '0' && q[1] <= '9' && strchr(".:,/-'", *q) && *q) {
          static const char *const sep[] = {"\xD9\xAB", ":", ",", "/", "-", "'"};  // "." -> Arabic decimal mark
          tok[k++] = sep[strchr(".:,/-'", *q) - ".:,/-'"];
          ++q;
        } else if (*q == '\'') {  // the minute and second marks after a time: 03'15''
          tok[k++] = "'";
          ++q;
        } else {
          break;
        }
      }
      while (k > 0)
        if (!put(tok[--k])) return as_is();
      p = q;
      after_digit = true;
      continue;
    }
    const Unit *u = nullptr;
    for (const Unit &k : units) {
      const size_t l = strlen(k.en);
      if (strncmp(p, k.en, l) == 0 && !is_alpha(p[l]) && (p == in || !is_alpha(p[-1]))) {
        u = &k;
        break;
      }
    }
    if (u) {
      if (u->spaced && after_digit && !put(" ")) return as_is();
      if (!put(u->ar)) return as_is();
      p += strlen(u->en);
      after_digit = false;
      continue;
    }
    if (is_alpha(c)) return as_is();  // other Latin text: leave it as it is
    char one[2] = {c, 0};
    if (!put(one)) return as_is();
    ++p;
    after_digit = false;
  }
  buf[o] = 0;
  return buf;
}

// True when the text holds an Arabic letter.
bool has_arabic(const char *t) {
  for (const unsigned char *p = (const unsigned char *)t; p && *p; ++p) {
    if (*p < 0xC0) continue;
    uint32_t c = 0;
    if ((*p & 0xE0) == 0xC0 && p[1]) c = ((*p & 0x1F) << 6) | (p[1] & 0x3F);
    else if ((*p & 0xF0) == 0xE0 && p[1] && p[2]) c = ((*p & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
    if ((c >= 0x0600 && c <= 0x06FF) || (c >= 0x0750 && c <= 0x077F) || (c >= 0xFB50 && c <= 0xFDFF) ||
        (c >= 0xFE70 && c <= 0xFEFF))
      return true;
  }
  return false;
}

}  // namespace i18n
