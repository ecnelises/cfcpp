/* cf-test
purpose = "Keep a later pointer overload out of ordinary dependent lookup."
clauses = ["basic.lookup.argdep", "temp.dep.candidate"]
mode = "run"
result = 42
*/
template<class T> long f(T) { return 1; }
struct X {
  template<class T> friend int f(T *);
};
template<class T> int g(T v) { return f(v) + 41; }
template<class T> int f(T *) { return 9; }
int main() {
  int n;
  return g(&n);
}
