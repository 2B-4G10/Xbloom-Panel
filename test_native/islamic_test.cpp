// Hijri dates and prayer times, printed for a few known days (see test_native/run.sh).
#include <stdio.h>

#include <initializer_list>

#include "islamic.h"

int main() {
  const int days[][3] = {{2026, 12, 7}, {2027, 2, 8}, {2027, 3, 9}, {2026, 6, 21}, {2025, 3, 1}, {2077, 12, 31}};
  for (auto &d : days) {
    int hy, hm, hd;
    if (islamic::hijri(d[0], d[1], d[2], hy, hm, hd))
      printf("%04d-%02d-%02d  %d %s %d\n", d[0], d[1], d[2], hd, islamic::hijri_month(hm), hy);
    else
      printf("%04d-%02d-%02d  outside the table\n", d[0], d[1], d[2]);
    for (int c : {0, 1, 4}) {
      const islamic::City &city = islamic::city(c);
      const islamic::Times t = islamic::prayer_times(d[0], d[1], d[2], city.lat, city.lon, 3, hm == 9);
      printf("  %-8s", city.en);
      for (int p = 0; p < islamic::N_TIMES; ++p) printf(" %s %d:%02d", islamic::prayer_name(p), t.min[p] / 60, t.min[p] % 60);
      printf("\n");
    }
  }
  int at;
  bool tomorrow;
  const int p = islamic::next_prayer(2026, 12, 7, 22 * 60, islamic::city(0), at, tomorrow);
  printf("next after 22:00: %s %d:%02d%s\n", islamic::prayer_name(p), at / 60, at % 60, tomorrow ? " tomorrow" : "");
  return 0;
}
