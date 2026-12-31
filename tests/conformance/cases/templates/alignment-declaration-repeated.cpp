/* cf-test
purpose = "Combine multiple dependent and non-dependent alignment-specifiers."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  alignas(4) alignas(T) int a = 42;
  return a;
}
int main() { return f<int, 16>(); }
