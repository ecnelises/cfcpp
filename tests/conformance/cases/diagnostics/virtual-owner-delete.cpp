/* cf-test
purpose = "Instantiate member destruction when deleting a pointer to the derived type."
clauses = ["class.dtor", "expr.delete"]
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
void f(D *p) { delete p; }
int main() { return 42; }
