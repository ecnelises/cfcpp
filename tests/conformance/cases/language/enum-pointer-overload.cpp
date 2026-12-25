/* cf-test
purpose = "Resolve user-defined pointer addition before using a built-in unscoped enum conversion"
clauses = ["expr.add", "over.match.oper"]
mode = "run"
result = 42
*/
namespace N {
enum Index { one = 1 };
int operator+(int*, Index) { return 42; }
}
int main() {
  int a[] = {0, 1};
  return a + N::one;
}
