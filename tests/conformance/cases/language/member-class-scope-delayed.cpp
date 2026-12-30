/* cf-test
purpose = "Complete a specialization first named by an earlier pointer."
clauses = ["temp.mem", "temp.inst"]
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
A::B<int> *p;
template<class T> class A::B : public C {};
int main() { return A::B<int>{}.f(); }
