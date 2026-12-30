/* cf-test
purpose = "Keep the original access of a member template after its definition."
clauses = ["temp.mem", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };
  template<class T> class B;
};
template<class T> class A::B {
public:
  int f() { return 42; }
};
int main() { return A::B<int>{}.f(); } // cf-fail
