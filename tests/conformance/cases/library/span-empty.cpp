/* cf-test
purpose = "Empty views and their empty subranges retain null data without evaluating invalid pointer arithmetic."
clauses = ["span.cons","span.sub"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  std::span<int, 0> x{};
  std::span<int> s;
  return x.empty() && x.data() == nullptr && x.subspan<0>().empty() &&
                 s.begin() == s.end() && s.last(0).empty()
             ? 42
             : 1;
}
