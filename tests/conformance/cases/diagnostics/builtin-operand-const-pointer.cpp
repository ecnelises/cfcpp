/* cf-test
purpose = "A reference to a const pointer cannot be incremented."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  int *p;
  operator int *const &() { return p; }
};
int main() {
  int n[] = {0, 42};
  C c{n};
  return *++c; // cf-fail
}
