/* cf-test
purpose = "A scalar in parentheses is not a one-element braced initializer list."
clauses = ["dcl.init", "dcl.init.list", "over.match.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <initializer_list>
void f() {
  std::initializer_list<int> invalid(42); // cf-fail
}
