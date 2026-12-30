/* cf-test
purpose = "Require the member destructor for an explicit qualified destructor call."
clauses = ["class.dtor", "expr.prim.id.dtor"]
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
void f(D *p) { p->D::~D(); }
int main() { return 42; }
