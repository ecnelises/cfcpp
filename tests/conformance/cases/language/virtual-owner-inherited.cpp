/* cf-test
purpose = "Inspect a derived class layout before its owned object type is complete."
clauses = ["class.dtor", "temp.inst", "expr.sizeof"]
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
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
