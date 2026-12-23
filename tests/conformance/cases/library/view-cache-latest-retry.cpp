/* cf-test
purpose = "Retry dereference after the first transformation throws."
clauses = ["range.cache.latest.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <ranges>
#include <type_traits>
int main() {
  int n = 0;
  int a[] = {42};
  auto v = a | std::views::transform([&](int i) {
             if (++n == 1)
               throw 7;
             return i;
           }) |
           std::views::cache_latest;
  auto i = v.begin();
  try {
    (void)*i;
    return 1;
  } catch (int e) {
    if (e != 7)
      return 2;
  }
  int result = *i;
  return n == 2 && result == *i ? result : 3;
}
