/* cf-test
purpose = "Preserve a declared callee specialization in a constructor initializer."
clauses = ["temp.inst", "temp.expl.spec"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<> int leaf(S);
struct Data {
  int i;
  template<class T> Data(T t) : i(leaf(t)) {}
};
int use() { return Data(S{}).i; }
template<> int leaf(S t) { return t.value; }
int main() { return use(); }
