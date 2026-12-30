/* cf-test
purpose = "Check each element of an array member."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside(); // cf-fail
  }
};
struct Y {
  X row[3];
};
constexpr Y y{{{42}, {41}, {42}}};
int main() { return 42; }
