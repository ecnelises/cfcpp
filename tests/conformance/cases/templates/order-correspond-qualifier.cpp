/* cf-test
purpose = "Ignore top-level cv qualification on a value parameter."
clauses = ["temp.func.order", "temp.constr.order"]
mode = "run"
result = 42
*/
template <class T>
  requires(sizeof(T) > 0)
int pick(const T) {
  return 42;
}
template <class U> int pick(U) { return 0; }
int main() { return pick(1); }
