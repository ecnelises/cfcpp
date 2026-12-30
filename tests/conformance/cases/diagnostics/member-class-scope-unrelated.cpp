/* cf-test
purpose = "Do not grant access to another class's private nested type."
clauses = ["temp.mem", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Other {
  class C {};
};
class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
template<class T> class A::B : public Other::C {}; // cf-fail
int main() { return A::B<int>{}.f(); }
