/* cf-test
purpose = "Deduce a function template through a target pointer despite attributes."
clauses = ["temp.deduct.call", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> int f(T x [[maybe_unused]]) { return x; }
int main() {
  int (*p)(int) = f;
  return p(42);
}
