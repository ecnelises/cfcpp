/* cf-test
purpose = "Follow an explicitly defaulted destructor into a member."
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
  constexpr ~Y() = default;
};
constexpr Y y{{41}};
int main() { return 42; }
