/* cf-test
purpose = "A comparison result cannot bind to a non-const lvalue reference."
clauses = ["expr.spaceship", "dcl.init.ref"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <compare>
void f(std::strong_ordering &);
int main() { f(1 <=> 2); } // cf-fail
