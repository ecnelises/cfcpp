/* cf-test
purpose = "A bool reference cannot supply a built-in increment operand."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  bool b = false;
  operator bool &() { return b; }
};
int main() {
  C c;
  ++c; // cf-fail
  return 42;
}
