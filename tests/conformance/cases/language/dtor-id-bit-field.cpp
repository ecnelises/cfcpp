/* cf-test
purpose = "Evaluate a bit-field receiver once and preserve its neighboring field."
clauses = ["expr.prim.id.dtor", "class.bit", "expr.ref"]
mode = "run"
result = 42
*/
struct Bits {
  unsigned low : 4;
  unsigned high : 4;
};
using T = unsigned;
int calls;
Bits b{2, 7};
Bits &next() {
  ++calls;
  return b;
}
int main() {
  next().low.~T();
  return calls == 1 && b.high == 7 ? 42 : 1;
}
