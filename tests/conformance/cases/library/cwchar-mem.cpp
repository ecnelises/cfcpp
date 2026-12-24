/* cf-test
purpose = "Allow embedded nulls in wide memory operations and retain constness in search results."
clauses = ["cwchar.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
#include <type_traits>
int main() {
  const wchar_t a[] = {1, 2, 0, 42, 4};
  wchar_t b[5]{};
  static_assert(
      std::is_same_v<decltype(std::wmemchr(a, 42, 5)), const wchar_t *>);
  static_assert(std::is_same_v<decltype(std::wmemchr(b, 42, 5)), wchar_t *>);
  if (std::wmemcpy(b, a, 5) != b || std::wmemcmp(a, b, 5))
    return 1;
  if (std::wmemchr(b, 42, 3) || std::wmemchr(a, 42, 5) != a + 3)
    return 2;
  std::wmemmove(b, b + 1, 4);
  if (std::wmemset(b + 3, 1, 2) != b + 3 || b[4] != 1)
    return 3;
  return b[2];
}
