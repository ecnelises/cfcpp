/* cf-test
purpose = "Use the representation of a trivially copyable aggregate."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
#include <cstring>
struct S {
  int i, j;
};
int main() {
  alignas(S) unsigned char buf[sizeof(S)];
  S src{40, 2};
  std::memcpy(buf, &src, sizeof(src));
  auto p = std::start_lifetime_as<S>(buf);
  return p->i + p->j;
}
