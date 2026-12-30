/* cf-test
purpose = "Find the base type despite a data declaration with the same spelling."
clauses = ["temp.mem", "class.derived"]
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
  static int C;
};
template<class T> class A::B : public C {};
int main() { return A::B<int>{}.f(); }
