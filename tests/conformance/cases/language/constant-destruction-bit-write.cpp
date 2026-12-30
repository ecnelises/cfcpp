/* cf-test
purpose = "Write an ordinary bit-field adjacent to mutable bits."
clauses = ["expr.const", "class.bit"]
mode = "run"
result = 42
*/
void outside() {}
struct B {
  mutable unsigned x : 4;
  unsigned y : 4;
  constexpr ~B() { y = 1; }
};
constexpr B b{5, 6};
int main() { return 36 + b.y; }
