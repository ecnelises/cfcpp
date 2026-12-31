/* cf-test
purpose = "Expand a pack of integral alignment-specifiers."
clauses = ["dcl.align", "temp.variadic"]
mode = "run"
result = 42
*/
template<int... N> int f() {
  alignas(N...) int v = 42;
  return v;
}
int main() { return f<4, 8>(); }
