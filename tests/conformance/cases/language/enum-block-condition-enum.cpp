/* cf-test
purpose = "Refer to a prior enum in an if condition."
clauses = ["stmt.pre", "stmt.if"]
mode = "run"
result = 42
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  if (enum Key k = Good)
    return 42;
  return 42;
}
