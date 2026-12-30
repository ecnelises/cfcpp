/* cf-test
purpose = "Declare a function with the owner as parameter or result without materializing an object."
clauses = ["class.dtor", "dcl.fct"]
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
void f(D);
D make();
int main() { return 42; }
