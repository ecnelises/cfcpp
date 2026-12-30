/* cf-test
purpose = "Require destruction of a member for cleanup in a user-provided constructor."
clauses = ["class.dtor", "class.base.init", "temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct Ptr {
  T *p = nullptr;
  ~Ptr() { static_assert(sizeof(T) > 0); } // cf-fail
};
struct X;
struct B {
  virtual ~B();
  virtual void f();
};
struct D : B {
  Ptr<X> p;
  D() {}
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
