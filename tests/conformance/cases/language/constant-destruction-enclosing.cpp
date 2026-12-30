/* cf-test
purpose = "Let the enclosing destructor update a member before its destruction."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside();
  }
};
struct Y {
  X x;
  constexpr ~Y() { x.n = 42; }
};
constexpr Y y{{11}};
int main() { return y.x.n + 31; }
