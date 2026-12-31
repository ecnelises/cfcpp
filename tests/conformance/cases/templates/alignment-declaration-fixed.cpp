/* cf-test
purpose = "Bind a local variable after a literal alignment."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  alignas(16) int a = 42;
  return a;
}
int main() { return f<int, 16>(); }
