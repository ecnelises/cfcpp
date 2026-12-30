/* cf-test
purpose = "Select the deallocation function independently of subobject destruction."
clauses = ["class.dtor", "expr.delete"]
mode = "run"
result = 42
*/
int count;
struct X;
template<class T> struct P {
  T *p = nullptr;
  ~P() {
    static_assert(sizeof(T) > 0);
    count += 21;
    delete p;
  }
};
struct B {
  virtual ~B() { count += 21; }
};
struct D : B {
  P<X> p;
  static void operator delete(void *p) { ::operator delete(p); }
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
