/* cf-test
purpose = "Allow an abstract owner to retain its incomplete member dependency."
clauses = ["class.dtor", "class.abstract"]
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
  virtual int g() = 0;
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
