/* cf-test
purpose = "Refer to a prior class in a while condition."
clauses = ["stmt.pre", "stmt.while"]
mode = "run"
result = 42
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  while (struct V k = {})
    return 42;
  return 42;
}
