/* cf-test
purpose = "A default argument can reference a previously declared function specialization."
clauses = ["temp.dep.candidate", "temp.expl.spec"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<> int leaf(S);
template<class T> int read(int y = leaf(T{})) { return y; }
int use() { return read<S>(); }
template<> int leaf(S t) { return t.value; }
int main() { return use(); }
