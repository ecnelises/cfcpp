/* cf-test
purpose = "A sibling within a shared parent still cannot define the function."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
namespace N {
namespace C {
int f();
}
namespace D {
int C::f() { return 42; } // cf-fail
} // namespace D
} // namespace N
int main() { return 42; }
