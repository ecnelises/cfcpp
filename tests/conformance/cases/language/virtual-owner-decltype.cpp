/* cf-test
purpose = "Inspect an explicit destructor call with decltype."
clauses = ["class.dtor", "dcl.type.decltype"]
mode = "run"
result = 42
*/
int count;
struct X;
template<class T> struct P {
  T *p = nullptr;
  ~P() {
    static_assert(sizeof(T) > 0);
    count += 21;
    delete p;
  }
};
struct B {
  virtual ~B() { count += 21; }
};
struct D final : B {
  P<X> p;
};
D &g();
using T = decltype(g().~D());
int main() { return 42; }
