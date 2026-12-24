/* cf-test
purpose = "Preserve mutable storage and specialization identity."
clauses = ["temp.arg.template", "expr.prim.id"]
mode = "run"
result = 42
years = [26]
*/
template <class T> int count = 0;
template <template <class> auto V> void add() { V<int> += 2; }
int main() {
  count<int> = 40;
  add<count>();
  return count<int>;
}
