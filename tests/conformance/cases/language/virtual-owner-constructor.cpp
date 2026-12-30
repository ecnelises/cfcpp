/* cf-test
purpose = "Inspect a class with a defaulted constructor before the resource type is complete."
clauses = ["class.dtor", "class.default.ctor"]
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
  D() = default;
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
