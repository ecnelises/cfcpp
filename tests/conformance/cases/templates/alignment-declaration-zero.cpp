/* cf-test
purpose = "Ignore an alignment request of zero."
clauses = ["dcl.align"]
mode = "run"
result = 42
*/
template<class T, int N> int f() {
  alignas(0) int a = 42;
  return a;
}
int main() { return f<int, 16>(); }
