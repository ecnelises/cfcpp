/* cf-test
purpose = "Do not implicitly start an array element lacking an implicit lifetime."
clauses = ["obj.lifetime","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [23,26]
*/
#include <memory>
#include <type_traits>
struct X {
  int n;
  ~X() {}
};
int main() {
  alignas(X) unsigned char data[2 * sizeof(X)] = {};
  auto p = std::start_lifetime_as_array<X>(data, 2);
  return p[0].n; // cf-fail
}
