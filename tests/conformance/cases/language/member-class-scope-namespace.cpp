/* cf-test
purpose = "Define the member in an enclosing namespace."
clauses = ["temp.mem", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace n {
class A {
  class C {
  public:
    int f() const { return 42; }
  };

public:
  template<class T> class B;
};
} // namespace n
template<class T> class n::A::B : public C {};
int main() { return n::A::B<int>{}.f(); }
