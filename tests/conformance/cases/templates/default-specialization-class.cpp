/* cf-test
purpose = "Define a variable template of fixed class type."
clauses = ["temp.inst", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr X x;
int main() { return x<int>.n; }
