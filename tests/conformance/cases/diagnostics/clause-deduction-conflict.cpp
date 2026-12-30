/* cf-test
purpose = "Keep checking the agreement of typed elements separated by empty braces."
clauses = ["dcl.type.auto.deduct", "temp.deduct.call"]
mode = "diagnose"
code = "E.deduction.list"
*/
#include <initializer_list>
int main() {
  auto items = {1, {}, 2L}; // cf-fail
  return 42;
}
