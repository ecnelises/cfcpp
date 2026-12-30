/* cf-test
purpose = "Repeated calls still require the eventual definition to be valid."
clauses = ["temp.point", "temp.inst"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<class T> int read(T t) { return leaf(t); }
int use() { return read(S{}) + read(S{}) - 42; }
template<class T> int leaf(T t) { return t.missing(); } // cf-fail
int main() { return use(); }
