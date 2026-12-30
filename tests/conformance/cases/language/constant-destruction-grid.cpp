/* cf-test
purpose = "Traverse both array dimensions."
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
constexpr X arr[][2] = {{{42}, {42}}, {{42}, {42}}};
int main() { return arr[1][1].n; }
