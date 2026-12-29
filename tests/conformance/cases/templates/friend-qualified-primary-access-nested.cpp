/* cf-test
purpose = "Permit a nested class to nominate a private member of its enclosing class."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
class A {
  template<class T> int f(T v) { return 42; }
  class X {
    template<class T> friend int A::f(T);
  };
};
int main() { return 42; }
