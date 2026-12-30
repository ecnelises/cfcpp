/* cf-test
purpose = "Use a private base through an explicit qualifier."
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
template<class T> class A::B : public A::C {};
int main() { return A::B<int>{}.f(); }
