/* cf-test
purpose = "First one and zero positions count from the named end and start at one."
clauses = ["stdbit.h.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <stdbit.h>

int main() {
  if (stdc_first_leading_one_uc(0) || stdc_first_trailing_one_us(0))
    return 1;
  if (stdc_first_leading_zero_ui(~0u) || stdc_first_trailing_zero_ull(~0ull))
    return 2;
  if (stdc_first_leading_zero_uc(0xf1) != 5 ||
      stdc_first_trailing_zero_uc(0x7f) != 8)
    return 3;
  if (stdc_first_leading_one_us(2) != 15 ||
      stdc_first_trailing_one_us(0x8000) != 16)
    return 4;
  return stdc_first_leading_one_ui(0x80000000u) == 1 &&
                 stdc_first_trailing_one_ull(1ull << 41) == 42
             ? 42
             : 5;
}
