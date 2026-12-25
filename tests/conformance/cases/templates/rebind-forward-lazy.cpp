/* cf-test
purpose = "An unevaluated query leaves an invalid dependent body uninstantiated when the definition arrives."
clauses = ["temp.inst", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> int get(T);
static_assert(sizeof(get(0)) == sizeof(int));
template<class U> int get(U) {
  static_assert(sizeof(U) == 0);
  return 0;
}
int main() { return 42; }
