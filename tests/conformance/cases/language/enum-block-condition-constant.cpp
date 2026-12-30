/* cf-test
purpose = "Keep constexpr valid in a condition declaration."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  for (; constexpr int n = 42;)
    return 42;
  return 42;
}
