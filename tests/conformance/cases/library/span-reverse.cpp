/* cf-test
purpose = "A const view object still permits mutation of mutable elements through its reverse iterator."
clauses = ["span.iterators","span.elem"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[]{40, 2};
  const std::span s(a);
  *s.rbegin() = 3;
  return *(s.rend() - 1) + s[1] - 1;
}
