/* cf-test
purpose = "Start a nontrivial element separately after creating the containing array."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
struct X {
  int a;
  X(int x) : a(x) {}
  ~X() { a = 0; }
};
int main() {
  alignas(X) unsigned char b[sizeof(X) * 2];
  X *p = std::start_lifetime_as_array<X>(b, 2);
  std::construct_at(p + 1, 42);
  int r = p[1].a;
  std::destroy_at(p + 1);
  return r;
}
