/* cf-test
purpose = "Diagnose a deleted base constructor selected by overload resolution."
clauses = ["class.inhctor.init", "over.match.ctor"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct B {
  B(int) = delete;
  B(long) {}
};
struct D : B {
  using B::B;
};
int main() {
  D d(1); // cf-fail
}
