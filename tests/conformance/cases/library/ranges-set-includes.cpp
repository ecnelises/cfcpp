/* cf-test
purpose = "Require each occurrence of the proposed subset."
clauses = ["includes"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
int main() {
  int a[] = {2, 2, 40}, b[] = {2, 40}, c[] = {40, 40};
  return std::ranges::includes(a, b) && !std::ranges::includes(a, c) &&
                 !std::includes(b, b + 2, a, a + 3)
             ? 42
             : 1;
}
