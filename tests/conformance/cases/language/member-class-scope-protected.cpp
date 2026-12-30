/* cf-test
purpose = "Reach a protected nested type."
clauses = ["temp.mem", "class.access"]
mode = "run"
result = 42
*/
class A {
protected:
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
template<class T> class A::B : public C {};
int main() { return A::B<int>{}.f(); }
