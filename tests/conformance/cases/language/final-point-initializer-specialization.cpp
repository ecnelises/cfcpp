/* cf-test
purpose = "A default member initializer can reference a declared function specialization."
clauses = ["temp.dep.candidate", "temp.expl.spec"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<> int leaf(S);
template<class T> struct Data {
  int i = leaf(T{});
};
int use() { return Data<S>{}.i; }
template<> int leaf(S t) { return t.value; }
int main() { return use(); }
