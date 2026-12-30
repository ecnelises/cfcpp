/* cf-test
purpose = "Observe an invalidating write from the enclosing destructor."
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
  X x;
  constexpr ~Y() { x.n = 21; }
};
constexpr Y y{{42}};
int main() { return 42; }
