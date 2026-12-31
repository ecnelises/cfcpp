/* cf-test
purpose = "Recognize a declaration after an alignment-specifier followed by an attribute."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  alignas(T) [[maybe_unused]] unsigned char a[sizeof(T)]{};
  a[0] = 42;
  return a[0];
}
int main() { return f<int, 16>(); }
