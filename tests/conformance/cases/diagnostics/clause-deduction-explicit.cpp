/* cf-test
purpose = "Diagnose the explicit constructor required to copy-list-initialize an element."
clauses = ["dcl.type.auto.deduct", "over.match.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
#include <initializer_list>
struct X {
  explicit X(int) {}
};
int main() {
  auto items = {X(1), {2}}; // cf-fail
  return 42;
}
