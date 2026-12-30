/* cf-test
purpose = "Reject increment through a void pointer reference."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
struct C {
  void *p;
  operator void *&() { return p; }
};
int main() {
  C c{};
  ++c; // cf-fail
  return 42;
}
