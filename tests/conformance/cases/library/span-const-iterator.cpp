/* cf-test
purpose = "Const iterators expose const references and reverse traversal."
clauses = ["span.iterators"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
#include <span>
int main() {
  int a[]{1, 2, 39};
  std::span s{a};
  static_assert(std::same_as<decltype(*s.cbegin()), const int &>);
  return *s.crbegin() + (s.cend() - s.cbegin());
}
