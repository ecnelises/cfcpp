/* cf-test
purpose = "Use the injected class name in a friend of a nested class."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class V> struct A {
  template<class T> int f(T v) { return v.n; }
  class X {
    template<class T> friend int A::f(T);
    int n = 42;
  };
};
int main() { return A<int>{}.f(A<int>::X{}); }
