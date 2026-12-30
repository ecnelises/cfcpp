/* cf-test
purpose = "Use the selected initializer only after substitution."
clauses = ["dcl.constexpr", "temp.inst"]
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
template<int N> constexpr X x{N - 1};
int main() { return x<43>.n; }
