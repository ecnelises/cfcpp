/* cf-test
purpose = "Compile-time slices of a fixed view expose the computed type and offset."
clauses = ["span.sub"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[]{7, 20, 1, 21};
  std::span x{a};
  auto tail = x.subspan<1>();
  static_assert(decltype(tail)::extent == 3);
  return tail.first<1>().front() + tail.last<1>().back() +
         tail.subspan<1, 1>()[0];
}
