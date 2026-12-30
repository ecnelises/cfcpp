/* cf-test
purpose = "Check a successfully initialized variable template specialization."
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
template<int N> constexpr X x{N};
int main() { return x<42>.n; }
