/* cf-test
purpose = "A bare nullptr cannot deduce the second pointer-to-member type."
clauses = ["meta.member", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <type_traits>
struct A {
  int k;
};
bool g() { return std::is_corresponding_member(&A::k, nullptr); } // cf-fail
