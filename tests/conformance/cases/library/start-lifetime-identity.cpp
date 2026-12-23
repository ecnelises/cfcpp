/* cf-test
purpose = "Leave live classes and ordinary arrays unchanged without throwing."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_start_lifetime = 202603}
*/
#include <memory>
#include <new>
#include <type_traits>
struct A {
  int i, j;
};
constexpr int f() {
  A a{40, 2};
  std::start_lifetime(a);
  int b[] = {38, 2};
  std::start_lifetime(b);
  return a.i + a.j + b[0] - 38;
}
static_assert(f() == 42);
static_assert(noexcept(std::start_lifetime(*static_cast<A *>(nullptr))));
int main() { return f(); }
