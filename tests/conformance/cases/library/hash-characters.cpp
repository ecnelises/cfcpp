/* cf-test
purpose = "Wide and UTF strings agree with their corresponding view hash"
clauses = ["basic.string.hash","string.view.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <string>
template <class C> bool agrees(const C *s) {
  std::basic_string<C> a(s, 3);
  std::basic_string_view<C> b(s, 3);
  return std::hash<decltype(a)>{}(a) == std::hash<decltype(b)>{}(b);
}
int main() {
  return agrees(L"x\0y") && agrees(u8"x\0y") && agrees(u"x\0y") &&
                 agrees(U"x\0y")
             ? 42
             : 1;
}
