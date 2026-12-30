/* cf-test
purpose = "Require destruction of a member in a defined user-provided destructor."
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
struct D : B {
  P<X> p;
  ~D() {}
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
