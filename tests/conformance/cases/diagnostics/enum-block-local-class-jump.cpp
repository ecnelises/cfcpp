/* cf-test
purpose = "A local class member function has its own labels."
clauses = ["stmt.label", "class.local"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
  goto done; // cf-fail
  struct A {
    int f() {
    done:
      return 42;
    }
  };
  return 1;
}
