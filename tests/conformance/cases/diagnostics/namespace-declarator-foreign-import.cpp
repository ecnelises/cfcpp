/* cf-test
purpose = "A using-declaration does not grant ownership of a function."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
namespace A {
int f(int);
}
namespace N {
using A::f;
}
int N::f(int i) { return i; } // cf-fail
int main() { return N::f(42); }
