/* cf-test
purpose = "Check a qualified return type using the friend function context."
clauses = ["class.access"]
mode = "run"
result = 42
*/
class A {
  struct T {
    using U = int;
  };
  friend T::U f();
};
A::T::U f() { return 42; }
int main() { return f(); }
