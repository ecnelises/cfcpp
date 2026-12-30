/* cf-test
purpose = "Reject the missing outer template-head of an unspecialized enclosing class."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.member"
*/
template<class X> class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
template<class T> class A<int>::B : public A<int>::C {}; // cf-fail
int main() { return A<int>::B<int>{}.f(); }
