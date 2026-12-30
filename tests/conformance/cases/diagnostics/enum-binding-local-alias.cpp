/* cf-test
purpose = "Reject a block alias used as an enumeration tag."
clauses = ["dcl.type.elab", "dcl.typedef"]
mode = "diagnose"
code = "E.type.elaborated"
*/
int main() {
  enum E { v = 42 };
  using X = E;
  enum X a = v; // cf-fail
  return int(a);
}
