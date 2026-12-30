/* cf-test
purpose = "Reject direct expression use of a qualified constructor name."
clauses = ["class.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct C {
  int i = 42;
};
int main() { return C::C().i; } // cf-fail
