/* cf-test
purpose = "A pointer to a static data member is not a pointer-to-member argument."
clauses = ["meta.member", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <type_traits>
struct A {
  static int n;
};
bool g() { return std::is_pointer_interconvertible_with_class(&A::n); } // cf-fail
