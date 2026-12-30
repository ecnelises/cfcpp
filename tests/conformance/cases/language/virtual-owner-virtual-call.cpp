/* cf-test
purpose = "Call a virtual method through an existing pointer without demanding destruction."
clauses = ["class.dtor", "class.virtual"]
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
struct D : B {
  Ptr<X> p;
  D();
};
void f(D *p) { p->f(); }
int main() { return sizeof(D) > 0 ? 42 : 0; }
