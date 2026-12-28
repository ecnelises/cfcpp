/* cf-test
purpose = "Preserve a one-past base pointer returned by an immediate function in a run-time subtraction."
clauses = ["expr.const", "expr.add", "class.derived"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct Both : Base {
  int extra;
};
constexpr Both objects[2]{};
constexpr const Base *p = &objects[1];
consteval const Base *end() {
  const Base *q = &objects[1];
  return q + 1;
}
int main() { return end() - p == 1 ? 42 : 1; }
