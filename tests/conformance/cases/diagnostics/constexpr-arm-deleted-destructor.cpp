/* cf-test
purpose = "Check a potentially invoked deleted destructor."
clauses = ["stmt.if", "class.dtor"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct A {
  ~A() = delete;
};
int main() {
  if constexpr (false) {
    A x; // cf-fail
  }
  return 42;
}
