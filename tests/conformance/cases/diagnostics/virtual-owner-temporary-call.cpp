/* cf-test
purpose = "A discarded class result still requires temporary destruction."
clauses = ["class.dtor", "class.temporary"]
mode = "diagnose"
code = "E.sema"
*/
int count;
struct X;
template<class T> struct P {
  T *p = nullptr;
  ~P() {
    static_assert(sizeof(T) > 0); // cf-fail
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
D make();
int main() {
  make();
  return 42;
}
