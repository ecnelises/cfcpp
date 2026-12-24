/* cf-test
purpose = "Check the maximum encoding name length before copying the input."
clauses = ["text.encoding.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <text_encoding>
int main() {
  const char name[] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
  auto e = std::text_encoding(name); // cf-fail
  return int(e.mib());
}
