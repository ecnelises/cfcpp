/* cf-test
purpose = "Leave unrelated invalid dependent bodies uninstantiated."
clauses = ["temp.point", "temp.inst"]
mode = "run"
result = 42
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T) { return 42; }
template<class T> int read(T t) { return leaf(t); }
int use() { return read(S{}); }
template<class T> int unused(T t) { return t.invalid(); }
int main() { return use(); }
