/* cf-test
purpose = "Track the active variant separately for each array element."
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
constexpr U u[2] = {{42}, {42}};
int main() { return u[1].n; }
