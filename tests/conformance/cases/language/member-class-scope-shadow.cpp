/* cf-test
purpose = "Prefer a private nested type to the unrelated global type."
clauses = ["temp.mem", "basic.scope.class"]
mode = "run"
result = 42
*/
struct C {
  int f() { return 1; }
};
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
