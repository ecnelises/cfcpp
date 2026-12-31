/* cf-test
purpose = "Bind the second local in a declaration list."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int f(T t) {
    int n = 0, m = t;
    return get(m);
  }
  static int get(int x) { return x; }
};
int main() { return A<int>{}.f(42); }
