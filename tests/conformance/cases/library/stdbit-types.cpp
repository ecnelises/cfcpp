/* cf-test
purpose = "Return unsigned counts, boolean predicates and powers of the input width."
clauses = ["stdbit.h.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <stdbit.h>

#include <type_traits>
static_assert(std::is_same_v<decltype(stdc_bit_floor_uc(1)), unsigned char>);
static_assert(std::is_same_v<decltype(stdc_bit_ceil_us(1)), unsigned short>);
static_assert(std::is_same_v<decltype(stdc_bit_ceil(1ul)), unsigned long>);
static_assert(
    std::is_same_v<decltype(stdc_bit_floor(1ull)), unsigned long long>);
static_assert(std::is_same_v<decltype(stdc_bit_width_uc(0)), unsigned int>);
static_assert(std::is_unsigned_v<decltype(stdc_count_ones(42u))>);
static_assert(std::is_same_v<decltype(stdc_has_single_bit(42u)), bool>);
int main() {
  unsigned (*count)(unsigned short) = stdc_count_ones_us;
  unsigned (*width)(unsigned long) = stdc_bit_width_ul;
  bool (*test)(unsigned) = stdc_has_single_bit_ui;
  return test(4096) && width(1024) == 11 && count(255) == 8 ? 42 : 1;
}
