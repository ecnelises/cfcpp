/* cf-test
purpose = "Reject an embedded null even in a counted encoding name."
clauses = ["text.encoding.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <text_encoding>
int main() {
  auto e = std::text_encoding(std::string_view("abc\0x", 5)); // cf-fail
  return int(e.mib());
}
