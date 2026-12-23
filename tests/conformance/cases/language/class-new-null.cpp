/* cf-test
purpose = "Skip initialization when a nonthrowing allocation returns null."
clauses = ["class.free","expr.new","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
#include <new>
#include <cstdlib>
int count;
struct S {
  S() { ++count; }
  void *operator new(std::size_t) noexcept { return nullptr; }
};
int main() {
  S *p = new S;
  return !p && count == 0 ? 42 : 1;
}
