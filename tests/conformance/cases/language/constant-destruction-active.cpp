/* cf-test
purpose = "Select the non-mutable union member even when an inactive mutable variant overlaps it."
clauses = ["dcl.constexpr", "class.union"]
mode = "run"
result = 42
*/
void outside() {}
union U {
  int n;
  mutable int m;
  constexpr ~U() {
    if (n != 42)
      outside();
  }
};
constexpr U u{42};
int main() { return u.n; }
