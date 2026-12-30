/* cf-test
purpose = "Instantiate the initializer and validate destruction of a static member on use."
clauses = ["dcl.constexpr", "temp.inst"]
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
template<int N> struct Y {
  static constexpr X x{N};
};
int main() { return Y<11>::x.n + 31; }
