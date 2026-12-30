/* cf-test
purpose = "Defer a virtual destructor defaulted on its first declaration."
clauses = ["class.dtor", "dcl.fct.def.default"]
mode = "run"
result = 42
*/
template<class T> struct Ptr {
  T *p = nullptr;
  ~Ptr() { static_assert(sizeof(T) > 0); }
};
struct X;
struct B {
  virtual ~B();
  virtual void f();
};
struct D {
  virtual ~D() = default;
  Ptr<X> p;
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
