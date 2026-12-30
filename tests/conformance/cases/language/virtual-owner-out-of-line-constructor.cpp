/* cf-test
purpose = "Construct and delete a derived object after an out-of-line constructor definition."
clauses = ["expr.delete", "class.base.init"]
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
  D();
};
struct X {
  int i;
};
D::D() {}
int main() {
  B *p = new D;
  delete p;
  return count;
}
