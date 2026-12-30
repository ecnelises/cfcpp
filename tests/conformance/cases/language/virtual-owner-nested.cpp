/* cf-test
purpose = "Use a nested forward declaration as the incomplete resource type."
clauses = ["class.dtor", "temp.inst"]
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
  struct X;
  Ptr<X> p;
  D();
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
