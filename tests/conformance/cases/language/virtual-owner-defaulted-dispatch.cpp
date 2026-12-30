/* cf-test
purpose = "Dispatch to a destructor explicitly defaulted at first declaration."
clauses = ["expr.delete", "class.dtor", "dcl.fct.def.default"]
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
  ~D() = default;
};
struct X {
  int i;
};
int main() {
  B *p = new D;
  delete p;
  return count;
}
