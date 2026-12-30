/* cf-test
purpose = "Reject increment through a function pointer reference."
clauses = ["over.built"]
mode = "diagnose"
code = "E.sema"
*/
using F = int (*)();
struct C {
  F p;
  operator F &() { return p; }
};
int main() {
  C c{};
  ++c; // cf-fail
  return 42;
}
