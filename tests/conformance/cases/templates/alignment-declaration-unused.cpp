/* cf-test
purpose = "Record the name in an uninstantiated definition."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
template<class T> int f() {
  alignas(8) int v = 42;
  return v;
}
constexpr int future(int) { return 8; }
int main() { return 42; }
