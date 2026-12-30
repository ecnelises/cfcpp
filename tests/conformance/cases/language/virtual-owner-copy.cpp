/* cf-test
purpose = "Destroy distinct member objects in an owner and its copy."
clauses = ["expr.delete", "class.copy.ctor", "class.dtor"]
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
  {
    D a;
    {
      D b(a);
    }
  }
  return count / 2;
}
