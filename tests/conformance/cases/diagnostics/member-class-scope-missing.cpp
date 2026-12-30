/* cf-test
purpose = "Reject an undeclared member even when its body would compile."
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
};
template<class T> class A::B { // cf-fail
public:
  int f() { return 42; }
};
int main() { return A::B<int>{}.f(); }
