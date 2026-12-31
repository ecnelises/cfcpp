/* cf-test
purpose = "Name a placeholder variable after a constant template parameter alignment."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  alignas(N) auto a = T(42);
  return a;
}
int main() { return f<int, 16>(); }
