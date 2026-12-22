/* cf-test
purpose = "A constexpr class value in block scope can initialize a template parameter object"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
template <auto V> int read() { return V.n; }
int main() {
  constexpr X x{42};
  return read<x>();
}
