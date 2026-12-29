/* cf-test
purpose = "A sibling namespace cannot define the function."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
namespace N {
int f();
}
namespace M {
int N::f() { return 42; } // cf-fail
} // namespace M
int main() { return N::f(); }
