/* cf-test
purpose = "Suffixed entry points narrow once and generic templates evaluate once."
clauses = ["stdbit.h.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <stdbit.h>

int main() {
  unsigned n = 41;
  if (stdc_leading_zeros_uc(256u) != 8 || stdc_count_ones_uc(257u) != 1)
    return 1;
  if (stdc_trailing_ones_us(131071u) != 16 ||
      stdc_leading_ones_ull(~0ull) != 64)
    return 2;
  if (stdc_count_zeros_ul(0) != 8 * sizeof(long) ||
      stdc_trailing_zeros_ui(32) != 5)
    return 3;
  if (stdc_bit_width(++n) != 6)
    return 4;
  return n;
}
