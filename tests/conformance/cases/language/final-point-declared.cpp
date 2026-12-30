/* cf-test
purpose = "Resolve a previously declared explicit specialization defined later."
clauses = ["temp.point", "temp.expl.spec"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<> int leaf(S);
template<class T> int read(T t) { return leaf(t); }
int use() { return read(S{}); }
template<> int leaf(S t) { return t.value; }
int main() { return use(); }
