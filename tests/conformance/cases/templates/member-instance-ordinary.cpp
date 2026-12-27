/* cf-test
purpose = "A non-template member of an implicitly instantiated class retains its single specialization head."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct S {
  int f(T n) { return 1; }
};
template<> int S<int>::f(int n) { return n; }
int main() { return S<int>{}.f(42); }
