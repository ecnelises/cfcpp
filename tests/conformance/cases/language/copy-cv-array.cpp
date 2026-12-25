/* cf-test
purpose = "The copying parameter applies to every element of nested arrays."
clauses = ["class.copy.ctor"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  constexpr Value() : n(0) {}
  constexpr Value(Value&) : n(17) {}
  constexpr Value(const Value&) noexcept : n(25) {}
};
struct Row { Value cell[2][2]; mutable Value extra[2]; };
int main() {
  const Row a{};
  Row b = a;
  return b.cell[1][1].n + b.extra[1].n;
}
