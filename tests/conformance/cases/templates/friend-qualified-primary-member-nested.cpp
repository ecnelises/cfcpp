/* cf-test
purpose = "Find the member template inside a nested class."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct Outer {
  struct A {
    template<class T> int f(T v) { return v.n; }
  };
};
class X {
  template<class T> friend int Outer::A::f(T);
  int n = 42;
};
int main() { return Outer::A{}.f(X{}); }
