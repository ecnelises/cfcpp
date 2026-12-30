/* cf-test
purpose = "Reject a local using-declaration for a private member enumerator."
clauses = ["class.access", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  enum E { v = 42 };
};
int main() {
  using A::v; // cf-fail
  return v;
}
