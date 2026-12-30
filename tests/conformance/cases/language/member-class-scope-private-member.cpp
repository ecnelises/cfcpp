/* cf-test
purpose = "Use a private member template through an enclosing class function."
clauses = ["temp.mem", "class.access"]
mode = "run"
result = 42
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };
  template<class T> class B;

public:
  static int call();
};
template<class T> class A::B : public C {};
int A::call() { return B<int>{}.f(); }
int main() { return A::call(); }
