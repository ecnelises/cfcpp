/* cf-test
purpose = "Defer a call with a dependent argument in the alignment operand."
clauses = ["temp.res"]
mode = "run"
result = 42
*/
template<class T> int f() {
  alignas(probe(T{})) int v = 42;
  return v;
}
constexpr int future(int) { return 8; }
int main() { return 42; }
