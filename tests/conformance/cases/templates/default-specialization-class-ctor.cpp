/* cf-test
purpose = "Execute a constexpr constructor for a fixed class type."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X() : n(42) {}
};
template<class T> constexpr X x;
int main() { return x<int>.n; }
