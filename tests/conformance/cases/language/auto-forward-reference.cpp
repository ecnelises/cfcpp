/* cf-test
purpose = "An unqualified forwarding reference retains the category of its initializer."
clauses = ["dcl.type.auto.deduct", "dcl.ref"]
mode = "run"
result = 42
*/
#include <concepts>
int main() {
  int n = 42;
  auto &&l = n;
  const auto &&r = 42;
  auto *&&p = &n;
  static_assert(std::same_as<decltype(l), int &>);
  static_assert(std::same_as<decltype(r), const int &&>);
  static_assert(std::same_as<decltype(p), int *&&>);
  return *p == r ? l : 0;
}
