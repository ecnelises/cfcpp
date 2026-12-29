/* cf-test
purpose = "Do not inject the name outside the innermost namespace."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace N {
struct A {
  struct S *p;
};
} // namespace N
S *p; // cf-fail
int main() { return 42; }
