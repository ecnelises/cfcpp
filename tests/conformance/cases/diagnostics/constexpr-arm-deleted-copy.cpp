/* cf-test
purpose = "Check the selected copy constructor in a discarded initialization."
clauses = ["stmt.if", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct A {
  A() {}
  A(const A &) = delete;
};
int main() {
  A x;
  if constexpr (false) {
    A y = x; // cf-fail
  }
  return 42;
}
