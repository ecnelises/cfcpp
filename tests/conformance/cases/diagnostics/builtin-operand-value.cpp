/* cf-test
purpose = "An arithmetic prvalue cannot serve as the increment target."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  operator int() const { return 41; }
};
int main() {
  C c;
  return ++c; // cf-fail
}
