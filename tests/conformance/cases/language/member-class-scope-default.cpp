/* cf-test
purpose = "Rebind parameter names while keeping a default from the first declaration."
clauses = ["temp.mem", "temp.param"]
mode = "run"
result = 42
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class U = int> class B;
};
template<class T> class A::B : public C {};
int main() { return A::B<>{}.f(); }
