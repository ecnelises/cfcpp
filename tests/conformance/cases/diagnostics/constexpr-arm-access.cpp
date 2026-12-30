/* cf-test
purpose = "Enforce access on a static method selected in the discarded arm."
clauses = ["stmt.if", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
private:
  static int f();
};
int main() {
  if constexpr (false)
    return A::f(); // cf-fail
  return 42;
}
