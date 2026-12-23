/* cf-test
purpose = "Reallocating invalidates access through an earlier character pointer."
clauses = ["string.capacity","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <string>
int main() {
  std::string s(90, 'x');
  auto p = s.data();
  s.reserve(s.capacity() + 128);
  return *p; // cf-fail
}
