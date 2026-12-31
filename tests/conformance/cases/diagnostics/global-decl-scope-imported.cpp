/* cf-test
purpose = "Exclude a declaration introduced only by a using-declaration."
clauses = ["dcl.meaning", "namespace.udecl"]
mode = "diagnose"
code = "E.namespace.definition"
*/
namespace N {
int g();
}
using N::g;
int ::g() { return 42; } // cf-fail
int main() { return 42; }
