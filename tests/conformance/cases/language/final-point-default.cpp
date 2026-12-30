/* cf-test
purpose = "Use the visible declaration in a default argument and instantiate the later definition."
clauses = ["temp.inst", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<class T> int read(int y = leaf(T{})) { return y; }
int use() { return read<S>(); }
template<class T> int leaf(T t) { return t.value; }
int main() { return use(); }
