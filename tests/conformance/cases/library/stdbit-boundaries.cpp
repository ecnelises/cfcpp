/* cf-test
purpose = "Bit utilities handle zero and the largest representable power of two."
clauses = ["stdbit.h.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <stdbit.h>

int main() {
  if (stdc_bit_width(0ull) || stdc_bit_floor_ull(0) || stdc_bit_ceil_ul(0) != 1)
    return 1;
  if (stdc_bit_ceil_uc(127) != 128 ||
      stdc_bit_ceil_ull(1ull << 63) != (1ull << 63))
    return 2;
  if (stdc_bit_floor_ui(~0u) != (1u << 31) || stdc_bit_width_us(65535) != 16)
    return 3;
  unsigned long v = 1ul << (sizeof(long) * 8 - 1);
  return stdc_has_single_bit_ul(v) && stdc_bit_ceil(v) == v &&
                 !stdc_has_single_bit(0u)
             ? 42
             : 4;
}
