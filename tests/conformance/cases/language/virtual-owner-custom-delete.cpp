/* cf-test
purpose = "Run member destruction with a class-specific deallocator."
clauses = ["expr.delete", "class.free"]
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
struct X {
  int i;
};
int main() {
  B *p = new D;
  delete p;
  return count;
}
