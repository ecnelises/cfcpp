/* cf-test
purpose = "Diagnose access to an inactive union member during destruction."
clauses = ["dcl.constexpr", "class.union"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
union U {
  int n;
  int m;
  constexpr ~U() {
    if (m != 42) // cf-fail
      outside();
  }
};
constexpr U u{42};
int main() { return 42; }
