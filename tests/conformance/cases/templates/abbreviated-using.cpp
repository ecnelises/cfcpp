/* cf-test
purpose = "A using-declaration and a prior instantiation retain the identity of an abbreviated definition."
clauses = ["dcl.fct", "temp.over.link", "namespace.udecl", "temp.inst"]
mode = "run"
result = 42
*/
namespace N { int value(auto); }
using N::value;
int main() { return value(42); }
namespace N { int value(auto n) { return n; } }
