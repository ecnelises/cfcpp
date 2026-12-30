/* cf-test
purpose = "Instantiate the layout of a derived specialization without instantiating the member destructor."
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
template<class T> struct Y : B {
  Ptr<T> p;
};
using D = Y<X>;
int main() { return sizeof(D) > 0 ? 42 : 0; }
