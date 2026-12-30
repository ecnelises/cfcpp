/* cf-test
purpose = "Use a type alias as the enclosing qualifier."
clauses = ["temp.mem", "dcl.typedef"]
mode = "run"
result = 42
*/
class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
using Z = A;
template<class T> class Z::B : public C {};
int main() { return A::B<int>{}.f(); }
