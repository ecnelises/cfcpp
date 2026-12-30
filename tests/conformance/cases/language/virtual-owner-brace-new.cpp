/* cf-test
purpose = "Destroy a value initialized with braces after converting its pointer to the virtual base."
clauses = ["expr.delete", "expr.new", "class.dtor"]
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
struct D final : B {
  P<X> p;
};
struct X {
  int i;
};
int main() {
  D *d = new D{};
  B *b = d;
  delete b;
  return count;
}
