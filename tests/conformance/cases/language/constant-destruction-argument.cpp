/* cf-test
purpose = "Permit a class template argument whose destruction preserves the rules for constant expressions."
clauses = ["dcl.constexpr", "temp.param"]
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
template<X x> struct Key {
  static constexpr int value = x.n;
};
int main() { return Key<X{42}>::value; }
