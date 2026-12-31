/* cf-test
purpose = "Keep global qualification in the presence of a class member."
clauses = ["temp.dep.expr", "basic.lookup.qual"]
mode = "run"
result = 42
*/
int get(int n) { return n; }
template<class T> struct A {
  int f(T t) { return ::get(42); }
  static int get(int x) { return 1; }
};
int main() { return A<int>{}.f(42); }
