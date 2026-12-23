/* cf-test
purpose = "Bind outer and function template parameters through a nested class."
clauses = ["temp.mem.class","temp.mem"]
mode = "run"
result = 42
*/
template <class T> struct X {
  struct A {
    template <class U> T f(U);
  };
};
template <class V> template <class U> V X<V>::A::f(U n) { return n; }
int main() { return X<int>::A().f(42); }
