/* cf-test
purpose = "An alias in the class is not a class-name."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace N {
struct S {};
} // namespace N
struct A {
  using S = N::S;
  struct S *p; // cf-fail
};
int main() { return 42; }
