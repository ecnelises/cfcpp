/* cf-test
purpose = "Parse a standard attribute followed by an alignment-specifier."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  [[maybe_unused]] alignas(T) int a = 42;
  return a;
}
int main() { return f<int, 16>(); }
