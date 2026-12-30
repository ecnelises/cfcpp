/* cf-test
purpose = "Inherit through a private alias."
clauses = ["temp.mem", "class.access.nest"]
mode = "run"
result = 42
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };
  using D = C;

public:
  template<class T> class B;
};
template<class T> class A::B : public D {};
int main() { return A::B<int>{}.f(); }
