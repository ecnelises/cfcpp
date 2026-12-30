/* cf-test
purpose = "Supply a separate constructor and override declaration in a final class with an opaque member."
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
struct D final : B {
  Ptr<X> p;
  D();
  void f() override;
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
