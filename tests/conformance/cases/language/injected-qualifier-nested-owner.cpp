/* cf-test
purpose = "Access an elaborated nested type from its enclosing class."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class X {
  struct P {
    struct A {
      int x = 42;
    };
  };

public:
  static int f();
};
int X::f() {
  struct X::P::A a;
  return a.x;
}
int main() { return X::f(); }
