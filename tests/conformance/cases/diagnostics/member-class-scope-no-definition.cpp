/* cf-test
purpose = "Reject an out-of-class forward declaration."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.member.definition"
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
template<class T> class A::B; // cf-fail
int main() { return 42; }
