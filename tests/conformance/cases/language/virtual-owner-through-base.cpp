/* cf-test
purpose = "Delete through a base pointer returned by a separate factory."
clauses = ["expr.delete", "class.dtor"]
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
B *create() { return new D; }
int main() {
  delete create();
  return count;
}
