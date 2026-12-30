/* cf-test
purpose = "Require a complete resource when destroying an automatic owner."
clauses = ["class.dtor", "temp.inst"]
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
int main() {
  D obj;
  return 42;
}
