/* cf-test
purpose = "Look up members inside a spliced class"
clauses = ["expr.reflect", "basic.splice", "dcl.type.splice"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  using type = int;
  static constexpr int n = 42;
};
using X = typename[:^^S:] ::type;
int main() {
  X x = [:^^S:] ::n;
  return x;
}
