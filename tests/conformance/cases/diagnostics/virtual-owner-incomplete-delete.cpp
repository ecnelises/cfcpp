/* cf-test
purpose = "Require the definition of the owned resource at instantiation for a deleting function."
clauses = ["expr.delete", "class.dtor", "temp.inst"]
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
  D();
};
void f(D *p) { delete p; }
int main() { return sizeof(D) > 0 ? 42 : 0; }
