/* cf-test
purpose = "Preserve a final specifier before a private base."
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
};
template<class T> class A::B final : public C {};
int main() { return A::B<int>{}.f(); }
