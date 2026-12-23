/* cf-test
purpose = "Choosing the representation of an unscoped enum does not give it a fixed base."
clauses = ["dcl.enum","dcl.init.list"]
mode = "diagnose"
code = "E.type.conversion"
*/
enum Unfixed { A, B };
int main() {
  Unfixed u{1}; // cf-fail
}
