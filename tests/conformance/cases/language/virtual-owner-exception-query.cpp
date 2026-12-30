/* cf-test
purpose = "Query a destructor exception specification without instantiating the body."
clauses = ["class.dtor", "except.spec", "expr.unary.noexcept"]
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
static_assert(noexcept(((D *)0)->~D()));
int main() { return 42; }
