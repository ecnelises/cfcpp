/* cf-test
purpose = "A forward declaration cannot conceal an invalid dependent member in the later definition."
clauses = ["temp.point", "temp.inst"]
mode = "diagnose"
code = "E.lookup.member"
*/
struct S {
  int value = 42;
};
template<class T> int leaf(T);
template<class T> int inner(T t) { return leaf(t); }
template<class T> int read(T t) { return inner(t); }
int use() { return read(S{}); }
template<class T> int leaf(T t) { return t.missing(); } // cf-fail
int main() { return use(); }
