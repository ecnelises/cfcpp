/* cf-test
purpose = "Initialize a constexpr local from an immediate class result."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
struct X {
  int n;
};
consteval X make(int n) { return {n}; }
int main() {
  constexpr X x = make(42);
  return x.n;
}
