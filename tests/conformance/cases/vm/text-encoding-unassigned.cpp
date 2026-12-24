/* cf-test
purpose = "Reject an unassigned MIBenum value in the id constructor."
clauses = ["text.encoding.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <text_encoding>
int main() {
  auto e =
      std::text_encoding(static_cast<std::text_encoding::id>(33)); // cf-fail
  return int(e.mib());
}
