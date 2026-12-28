/* cf-test
purpose = "Retain the subobject selected by an immediate function that returns an xvalue."
clauses = ["expr.const", "expr.add", "dcl.ref"]
mode = "run"
result = 42
*/
struct Pair {
  int a;
  int b;
};
constexpr Pair p{1, 41};
constexpr auto q = &p.b;
consteval const int &&get() { return static_cast<const int &&>(p.b); }
int main() {
  const int &&a = get();
  return &a - q == 0 ? a + p.a : 1;
}
