/* cf-test
purpose = "Unary minus has no pointer candidate."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  operator int *() const { return nullptr; }
};
int main() { return -C{} == nullptr ? 42 : 0; } // cf-fail
