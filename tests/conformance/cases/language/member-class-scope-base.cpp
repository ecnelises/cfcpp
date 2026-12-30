/* cf-test
purpose = "Find a private nested base from the defining class scope."
clauses = ["temp.mem", "class.access.nest"]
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
template<class T> class A::B : public C {};
int main() { return A::B<int>{}.f(); }
