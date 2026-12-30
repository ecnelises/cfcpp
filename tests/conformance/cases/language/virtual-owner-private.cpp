/* cf-test
purpose = "Inspect a type with a private defaulted destructor without destroying it."
clauses = ["class.dtor", "class.access"]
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

private:
  ~D() = default;
};
int main() { return sizeof(D) > 0 ? 42 : 0; }
