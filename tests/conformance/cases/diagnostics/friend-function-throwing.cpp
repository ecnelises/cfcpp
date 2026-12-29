/* cf-test
purpose = "Require a compatible exception specification."
clauses = ["dcl.meaning", "except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
namespace L {
int f() noexcept;
namespace B {
class X {
  friend int L::f(); // cf-fail
};
} // namespace B
} // namespace L
int main() { return 42; }
