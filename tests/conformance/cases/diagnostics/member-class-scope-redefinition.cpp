/* cf-test
purpose = "Reject a second class definition."
clauses = ["temp.mem", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B {};
};
template<class T> class A::B : public C {}; // cf-fail
int main() { return A::B<int>{}.f(); }
