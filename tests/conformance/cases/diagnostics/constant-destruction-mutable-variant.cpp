/* cf-test
purpose = "Enforce the active mutable union variant even when an ordinary variant overlaps it."
clauses = ["expr.const", "class.union"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
union U {
  int n;
  mutable int m;
  constexpr ~U() {
    if (m != 42) // cf-fail
      outside();
  }
};
constexpr U u{.m = 42};
int main() { return 42; }
