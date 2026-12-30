/* cf-test
purpose = "Defer a qualified return type access until the member is known."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct T {
    using U = int;
  };

public:
  static T::U f();
};
A::T::U A::f() { return 42; }
int main() { return A::f(); }
