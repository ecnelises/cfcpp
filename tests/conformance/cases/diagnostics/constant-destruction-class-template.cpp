/* cf-test
purpose = "Check a destructor body that depends on a class template argument."
clauses = ["dcl.constexpr", "temp.inst"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside();
  }
};
template<int N> struct Y {
  constexpr ~Y() {
    if (N != 42)
      outside(); // cf-fail
  }
};
constexpr Y<11> y{};
int main() { return 42; }
