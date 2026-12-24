/* cf-test
purpose = "Constrain generic C bit operations to unsigned integer types."
clauses = ["stdbit.h.syn"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <stdbit.h>
int main() {
  return stdc_count_ones(char32_t(1)); // cf-fail
}
