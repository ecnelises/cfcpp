/* cf-test
purpose = "Reject a member definition in an unrelated namespace."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.scope"
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
namespace other {
template<class T> class A::B : public C {}; // cf-fail
} // namespace other
int main() { return A::B<int>{}.f(); }
