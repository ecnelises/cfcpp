/* cf-test
purpose = "Bind the names written in the definition of a nested template."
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
  template<class T> struct B;
};
template<class V> template<class X> struct A<V>::B {
  V x;
  X y;
};
int main() {
  A<int>::B<short> a{20, 22};
  return a.x + a.y;
}
