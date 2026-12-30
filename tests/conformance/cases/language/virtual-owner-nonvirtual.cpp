/* cf-test
purpose = "Keep a non-virtual destructor independent of other virtual methods."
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
struct D {
  virtual void f();
  Ptr<X> p;
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
