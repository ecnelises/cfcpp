/* cf-test
purpose = "Reject a typedef found in a base class."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
namespace N {
struct S {};
} // namespace N
struct B {
  using S = N::S;
};
struct A : B {
  struct S *p; // cf-fail
};
int main() { return 42; }
