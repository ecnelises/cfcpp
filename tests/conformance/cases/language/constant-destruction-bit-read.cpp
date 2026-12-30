/* cf-test
purpose = "Read a non-mutable bit-field sharing storage with a mutable bit-field."
clauses = ["expr.const", "class.bit"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  mutable unsigned n : 3;
  unsigned k : 4;
  constexpr ~X() {
    if (k != 2)
      outside();
  }
};
constexpr X x{5, 2};
int main() { return 40 + x.k; }
