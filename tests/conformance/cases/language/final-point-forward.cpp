/* cf-test
purpose = "Keep a dependent call to a function template defined after the caller."
clauses = ["temp.point", "temp.inst"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<class T> int read(T t) { return leaf(t); }
int use() { return read(S{}); }
template<class T> int leaf(T t) { return t.value; }
int main() { return use(); }
