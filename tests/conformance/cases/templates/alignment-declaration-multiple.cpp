/* cf-test
purpose = "Bind comma-separated declarators and references between them."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  alignas(T) const int a = 11, b = a + 20;
  return a + b;
}
int main() { return f<int, 16>(); }
