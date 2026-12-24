/* cf-test
purpose = "Reflection text cannot designate a constant pointer argument"
clauses = ["meta.reflection", "temp.arg.nontype"]
mode = "diagnose"
code = "E.template.address"
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {};
template <const char *> struct A {};
using T = A<identifier_of(^^S).data()>; // cf-fail

int main() { return 42; }
