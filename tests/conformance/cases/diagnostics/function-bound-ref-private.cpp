/* cf-test
purpose = "Reject a reference to a private static member function."
clauses = ["over.over", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct S {
private:
  static int f() {
    return 42;
  }
};
int main() {
  int (&r)() = S::f; // cf-fail
  return r();
}
