/* cf-test
purpose = "Substitute a renamed outer parameter in a default."
clauses = ["temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<class U> struct A {
private:
  struct C {
    int f() { return 42; }
  };

public:
  template<class T = U> struct B;
};
template<class V> template<class X> struct A<V>::B {
  V x;
  X y;
};
int main() {
  A<int>::B<> a{20, 22};
  return a.x + a.y;
}
