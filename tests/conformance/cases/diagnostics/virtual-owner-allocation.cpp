/* cf-test
purpose = "Require member cleanup when defining the constructor for new."
clauses = ["class.dtor", "class.base.init", "expr.new"]
mode = "diagnose"
code = "E.sema"
*/
int count;
struct X;
template<class T> struct P {
  T *p = nullptr;
  ~P() {
    static_assert(sizeof(T) > 0); // cf-fail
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
D *make() { return new D; }
int main() { return 42; }
