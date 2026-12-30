/* cf-test
purpose = "Destroy all subobjects at the end of a full-expression."
clauses = ["expr.delete", "class.temporary"]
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
  D{};
  return count;
}
