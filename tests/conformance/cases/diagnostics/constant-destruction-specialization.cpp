/* cf-test
purpose = "Diagnose the failing specialization of a variable template."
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
template<int N> constexpr X x{N};
int main() { return x<41>.n + 1; }
