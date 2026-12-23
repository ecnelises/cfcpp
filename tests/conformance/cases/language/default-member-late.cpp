/* cf-test
purpose = "Call a constexpr member declared later in the complete class"
clauses = ["class.mem","expr.prim.this"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int result = answer();
  constexpr int answer() const { return 42; }
};
constexpr X x{};
static_assert(x.result == 42);
int main() {
  X a;
  return a.result;
}
