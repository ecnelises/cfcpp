/* cf-test
purpose = "A mutable std::array selects its fixed-extent guide."
clauses = ["span.deduct","span.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  std::array<int, 2> a{40, 2};
  std::span s(a);
  return s.front() + s.size();
}
