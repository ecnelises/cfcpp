/* cf-test
purpose = "An intervening declaration can change where an identical predicate finds a name."
clauses = ["dcl.contract.func", "basic.def.odr"]
mode = "diagnose"
code = "E.contract.redeclaration"
years = [26]
*/
bool b;
namespace N {
void f() pre(b);
bool b;
void f() pre(b); // cf-fail
} // namespace N
