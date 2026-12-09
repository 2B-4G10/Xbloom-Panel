#include "islamic.h"

#include <math.h>
#include <time.h>

#include <initializer_list>

namespace islamic {
namespace {

// Stored as 32-bit numbers on purpose: the ESP32-S3 refuses 8/16-bit reads from flash.
const int HIJRI_FIRST_YEAR = 1439, HIJRI_FIRST_MONTH = 5;
const uint32_t HIJRI_STARTS[] = {
    17549, 17579, 17608, 17638, 17667, 17697, 17726, 17755, 17785, 17814,
    17844, 17873, 17903, 17933, 17963, 17992, 18022, 18051, 18081, 18110,
    18139, 18169, 18198, 18228, 18257, 18287, 18317, 18346, 18376, 18406,
    18435, 18465, 18494, 18523, 18553, 18582, 18612, 18641, 18671, 18700,
    18730, 18760, 18789, 18819, 18848, 18878, 18907, 18937, 18966, 18996,
    19025, 19055, 19084, 19114, 19143, 19173, 19203, 19232, 19262, 19291,
    19321, 19351, 19380, 19409, 19439, 19468, 19498, 19527, 19557, 19586,
    19616, 19646, 19676, 19705, 19735, 19764, 19793, 19823, 19852, 19881,
    19911, 19940, 19970, 20000, 20030, 20059, 20089, 20119, 20148, 20177,
    20207, 20236, 20265, 20295, 20324, 20354, 20384, 20414, 20443, 20473,
    20502, 20532, 20561, 20591, 20620, 20649, 20679, 20708, 20738, 20768,
    20797, 20827, 20857, 20886, 20916, 20945, 20975, 21004, 21033, 21063,
    21092, 21122, 21151, 21181, 21211, 21240, 21270, 21300, 21329, 21359,
    21388, 21418, 21447, 21476, 21506, 21535, 21565, 21594, 21624, 21654,
    21683, 21713, 21743, 21773, 21802, 21831, 21861, 21890, 21919, 21949,
    21979, 22008, 22038, 22068, 22097, 22127, 22157, 22186, 22215, 22245,
    22274, 22303, 22333, 22362, 22392, 22422, 22451, 22481, 22511, 22540,
    22570, 22599, 22629, 22658, 22687, 22717, 22746, 22776, 22805, 22835,
    22865, 22894, 22924, 22954, 22983, 23013, 23042, 23072, 23101, 23130,
    23160, 23189, 23219, 23249, 23278, 23308, 23337, 23367, 23397, 23426,
    23456, 23485, 23514, 23544, 23573, 23603, 23632, 23662, 23691, 23721,
    23751, 23781, 23810, 23840, 23869, 23898, 23928, 23957, 23986, 24016,
    24045, 24075, 24105, 24135, 24165, 24194, 24224, 24253, 24282, 24312,
    24341, 24370, 24400, 24429, 24459, 24489, 24519, 24548, 24578, 24608,
    24637, 24666, 24696, 24725, 24754, 24784, 24813, 24843, 24873, 24902,
    24932, 24962, 24991, 25021, 25050, 25080, 25109, 25138, 25168, 25197,
    25227, 25256, 25286, 25316, 25345, 25375, 25404, 25434, 25463, 25493,
    25523, 25552, 25581, 25611, 25640, 25670, 25699, 25729, 25759, 25788,
    25818, 25847, 25877, 25907, 25936, 25965, 25995, 26024, 26054, 26083,
    26113, 26142, 26172, 26202, 26232, 26261, 26291, 26320, 26350, 26379,
    26408, 26438, 26467, 26496, 26526, 26556, 26586, 26615, 26645, 26675,
    26704, 26734, 26763, 26792, 26822, 26851, 26880, 26910, 26940, 26969,
    26999, 27029, 27059, 27088, 27118, 27147, 27176, 27205, 27235, 27264,
    27294, 27324, 27353, 27383, 27413, 27442, 27472, 27502, 27531, 27560,
    27590, 27619, 27649, 27678, 27708, 27737, 27767, 27796, 27826, 27856,
    27885, 27915, 27944, 27974, 28003, 28033, 28062, 28091, 28121, 28150,
    28180, 28210, 28239, 28269, 28299, 28328, 28358, 28387, 28417, 28446,
    28475, 28505, 28534, 28564, 28594, 28623, 28653, 28683, 28712, 28742,
    28771, 28801, 28830, 28859, 28889, 28918, 28948, 28977, 29007, 29037,
    29066, 29096, 29126, 29155, 29185, 29214, 29243, 29273, 29302, 29332,
    29361, 29391, 29421, 29450, 29480, 29509, 29539, 29568, 29598, 29628,
    29657, 29686, 29716, 29745, 29775, 29804, 29834, 29863, 29893, 29923,
    29952, 29982, 30012, 30041, 30070, 30100, 30129, 30159, 30188, 30217,
    30247, 30277, 30306, 30336, 30366, 30396, 30425, 30454, 30484, 30513,
    30542, 30572, 30601, 30631, 30660, 30690, 30720, 30750, 30779, 30809,
    30838, 30868, 30897, 30926, 30956, 30985, 31014, 31044, 31074, 31104,
    31134, 31163, 31193, 31222, 31252, 31281, 31310, 31340, 31369, 31399,
    31428, 31458, 31488, 31517, 31547, 31577, 31606, 31636, 31665, 31694,
    31724, 31753, 31783, 31812, 31842, 31871, 31901, 31931, 31960, 31990,
    32019, 32049, 32078, 32108, 32137, 32167, 32196, 32226, 32255, 32285,
    32314, 32344, 32373, 32403, 32433, 32462, 32492, 32521, 32551, 32580,
    32610, 32639, 32668, 32698, 32727, 32757, 32787, 32817, 32847, 32876,
    32906, 32935, 32964, 32994, 33023, 33052, 33082, 33111, 33141, 33171,
    33201, 33230, 33260, 33290, 33319, 33348, 33378, 33407, 33436, 33466,
    33495, 33525, 33555, 33585, 33614, 33644, 33673, 33703, 33732, 33762,
    33791, 33820, 33850, 33879, 33909, 33939, 33968, 33998, 34028, 34057,
    34087, 34116, 34146, 34175, 34204, 34234, 34263, 34293, 34322, 34352,
    34382, 34411, 34441, 34471, 34500, 34530, 34559, 34589, 34618, 34647,
    34677, 34706, 34736, 34765, 34795, 34825, 34854, 34884, 34914, 34943,
    34973, 35002, 35031, 35061, 35090, 35120, 35149, 35179, 35208, 35238,
    35268, 35298, 35327, 35357, 35386, 35415, 35445, 35474, 35504, 35533,
    35563, 35592, 35622, 35652, 35681, 35711, 35741, 35770, 35799, 35829,
    35858, 35888, 35917, 35946, 35976, 36006, 36035, 36065, 36095, 36124,
    36154, 36183, 36213, 36242, 36272, 36301, 36330, 36360, 36390, 36419,
    36449, 36478, 36508, 36538, 36567, 36597, 36626, 36656, 36685, 36715,
    36744, 36773, 36803, 36832, 36862, 36892, 36922, 36951, 36981, 37010,
    37040, 37069, 37099, 37128, 37157, 37186, 37216, 37246, 37276, 37305,
    37335, 37365, 37394, 37424, 37453, 37482, 37512, 37541, 37570, 37600,
    37630, 37659, 37689, 37719, 37749, 37778, 37808, 37837, 37866, 37896,
    37925, 37954, 37984, 38014, 38043, 38073, 38103, 38132, 38162, 38191,
    38221, 38250, 38280, 38309, 38339, 38368, 38398, 38427, 38457, 38486,
    38516, 38546, 38575, 38605, 38634, 38664, 38693, 38723, 38752, 38782,
    38811, 38840, 38870, 38900, 38929, 38959, 38988, 39018, 39048, 39077,
    39107, 39136, 39166, 39195, 39224, 39254, 39283, 39313, 39342, 39372,
    39402, 39432, 39461,
};
const int HIJRI_N = sizeof(HIJRI_STARTS) / sizeof(HIJRI_STARTS[0]);

const City CITIES[] = {
    {"Riyadh", "الرياض", 24.7136f, 46.6753f},       {"Jeddah", "جدة", 21.4858f, 39.1925f},
    {"Makkah", "مكة المكرمة", 21.4225f, 39.8262f},  {"Madinah", "المدينة المنورة", 24.4672f, 39.6111f},
    {"Dammam", "الدمام", 26.4207f, 50.0888f},       {"Khobar", "الخبر", 26.2172f, 50.1971f},
    {"Al-Ahsa", "الأحساء", 25.3833f, 49.5864f},     {"Jubail", "الجبيل", 27.0046f, 49.6460f},
    {"Taif", "الطائف", 21.2703f, 40.4158f},         {"Buraidah", "بريدة", 26.3260f, 43.9750f},
    {"Hail", "حائل", 27.5114f, 41.7208f},           {"Tabuk", "تبوك", 28.3835f, 36.5662f},
    {"Abha", "أبها", 18.2164f, 42.5053f},           {"Khamis Mushait", "خميس مشيط", 18.3000f, 42.7333f},
    {"Jazan", "جازان", 16.8892f, 42.5511f},         {"Najran", "نجران", 17.4924f, 44.1277f},
    {"Al-Baha", "الباحة", 20.0129f, 41.4677f},      {"Yanbu", "ينبع", 24.0895f, 38.0618f},
    {"Al-Kharj", "الخرج", 24.1556f, 47.3120f},      {"Arar", "عرعر", 30.9753f, 41.0381f},
    {"Sakaka", "سكاكا", 29.9697f, 40.2064f},
};

const char *const MONTHS[12] = {"MUHARRAM", "SAFAR",   "RABI I",  "RABI II", "JUMADA I",   "JUMADA II",
                                "RAJAB",    "SHABAN",  "RAMADAN", "SHAWWAL", "DHUL QIDAH", "DHUL HIJJAH"};
const char *const MONTHS_AR[12] = {"محرم",   "صفر",  "ربيع الأول", "ربيع الآخر", "جمادى الأولى", "جمادى الآخرة",
                                   "رجب",    "شعبان", "رمضان",     "شوال",       "ذو القعدة",    "ذو الحجة"};
const char *const PRAYERS[N_TIMES] = {"FAJR", "SUNRISE", "DHUHR", "ASR", "MAGHRIB", "ISHA"};
const char *const PRAYERS_AR[N_TIMES] = {"الفجر", "الشروق", "الظهر", "العصر", "المغرب", "العشاء"};

// Days since 1 Jan 1970 of a Gregorian date (Howard Hinnant's days_from_civil).
long days_from_civil(int y, int m, int d) {
  y -= m <= 2;
  const long era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = (unsigned)(y - era * 400);
  const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (long)doe - 719468;
}

// ---- sun position (the PrayTimes.org method) -----------------------------------
const double PI = 3.14159265358979323846;
double rad(double d) { return d * PI / 180; }
double deg(double r) { return r * 180 / PI; }
double fix(double a, double b) {
  a = a - b * floor(a / b);
  return a < 0 ? a + b : a;
}

void sun(double jd, double &decl, double &eqt) {
  const double D = jd - 2451545.0;
  const double g = fix(357.529 + 0.98560028 * D, 360);
  const double q = fix(280.459 + 0.98564736 * D, 360);
  const double L = fix(q + 1.915 * sin(rad(g)) + 0.020 * sin(rad(2 * g)), 360);
  const double e = 23.439 - 0.00000036 * D;
  const double ra = fix(deg(atan2(cos(rad(e)) * sin(rad(L)), cos(rad(L)))) / 15, 24);
  eqt = q / 15 - ra;
  decl = deg(asin(sin(rad(e)) * sin(rad(L))));
}

struct Calc {
  double jd, lat;
  double mid_day(double t) const {
    double decl, eqt;
    sun(jd + t, decl, eqt);
    return fix(12 - eqt, 24);
  }
  // When the sun is `angle` degrees below the horizon; before noon if `ccw`.
  double angle_time(double angle, double t, bool ccw) const {
    double decl, eqt;
    sun(jd + t, decl, eqt);
    const double noon = mid_day(t);
    double c = (-sin(rad(angle)) - sin(rad(decl)) * sin(rad(lat))) / (cos(rad(decl)) * cos(rad(lat)));
    c = c > 1 ? 1 : c < -1 ? -1 : c;
    const double T = deg(acos(c)) / 15;
    return noon + (ccw ? -T : T);
  }
  double asr_time(double factor, double t) const {
    double decl, eqt;
    sun(jd + t, decl, eqt);
    const double angle = -deg(atan(1 / (factor + tan(rad(fabs(lat - decl))))));
    return angle_time(angle, t, false);
  }
};

}  // namespace

int city_count() { return (int)(sizeof(CITIES) / sizeof(CITIES[0])); }
const City &city(int i) { return CITIES[i >= 0 && i < city_count() ? i : 0]; }

bool hijri(int y, int m, int d, int &hy, int &hm, int &hd) {
  const long day = days_from_civil(y, m, d);
  if (day < (long)HIJRI_STARTS[0]) return false;
  for (int i = 0; i + 1 < HIJRI_N; ++i) {
    if (day >= (long)HIJRI_STARTS[i + 1]) continue;
    const int months = HIJRI_FIRST_MONTH - 1 + i;
    hy = HIJRI_FIRST_YEAR + months / 12;
    hm = months % 12 + 1;
    hd = (int)(day - (long)HIJRI_STARTS[i]) + 1;
    return true;
  }
  return false;
}

const char *hijri_month(int m) { return MONTHS[(m - 1 + 12) % 12]; }
const char *hijri_month_ar(int m) { return MONTHS_AR[(m - 1 + 12) % 12]; }
const char *prayer_name(int p) { return PRAYERS[p >= 0 && p < N_TIMES ? p : 0]; }
const char *prayer_name_ar(int p) { return PRAYERS_AR[p >= 0 && p < N_TIMES ? p : 0]; }

Times prayer_times(int y, int m, int d, double lat, double lon, double tz_hours, bool ramadan) {
  // Julian day at local midnight, shifted to the city's longitude.
  const double jd = 2440587.5 + days_from_civil(y, m, d) - lon / (15 * 24);
  const Calc c{jd, lat};
  // One refinement from rough guesses (hours), as PrayTimes does.
  double t[N_TIMES] = {5, 6, 12, 13, 18, 18};
  for (int pass = 0; pass < 2; ++pass) {
    double p[N_TIMES];
    for (int i = 0; i < N_TIMES; ++i) p[i] = t[i] / 24;
    t[FAJR] = c.angle_time(18.5, p[FAJR], true);
    t[SUNRISE] = c.angle_time(0.833, p[SUNRISE], true);
    t[DHUHR] = c.mid_day(p[DHUHR]);
    t[ASR] = c.asr_time(1, p[ASR]);
    t[MAGHRIB] = c.angle_time(0.833, p[MAGHRIB], false);
    t[ISHA] = t[MAGHRIB];
  }
  Times out;
  for (int i = 0; i < N_TIMES; ++i) {
    const double local = t[i] + tz_hours - lon / 15;
    out.min[i] = (int)floor(fix(local, 24) * 60 + 0.5);
  }
  out.min[ISHA] = out.min[MAGHRIB] + (ramadan ? 120 : 90);
  return out;
}

int next_prayer(int y, int m, int d, int now_min, const City &c, int &out_min, bool &tomorrow) {
  int hy, hm, hd;
  const bool ramadan = hijri(y, m, d, hy, hm, hd) && hm == 9;
  const Times t = prayer_times(y, m, d, c.lat, c.lon, 3, ramadan);
  tomorrow = false;
  for (int p : {FAJR, DHUHR, ASR, MAGHRIB, ISHA})
    if (t.min[p] > now_min) {
      out_min = t.min[p];
      return p;
    }
  // After Isha: tomorrow's Fajr (a day later moves it by a minute at most).
  struct tm next = {};
  next.tm_year = y - 1900;
  next.tm_mon = m - 1;
  next.tm_mday = d + 1;
  next.tm_hour = 12;
  const time_t when = mktime(&next);
  struct tm n;
  gmtime_r(&when, &n);
  const bool ramadan2 = hijri(n.tm_year + 1900, n.tm_mon + 1, n.tm_mday, hy, hm, hd) && hm == 9;
  out_min = prayer_times(n.tm_year + 1900, n.tm_mon + 1, n.tm_mday, c.lat, c.lon, 3, ramadan2).min[FAJR];
  tomorrow = true;
  return FAJR;
}

}  // namespace islamic
