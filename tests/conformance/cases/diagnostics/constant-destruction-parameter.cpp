/* cf-test
purpose = "Reject a template parameter object that cannot be destroyed in a constant expression."
clauses = ["dcl.constexpr", "temp.param"]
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
template<X x> struct Key {
  static constexpr int value = x.n;
};
int main() { return Key<X{41}>::value + 1; }
