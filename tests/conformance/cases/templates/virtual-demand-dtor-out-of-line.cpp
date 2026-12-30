/* cf-test
purpose = "Specialize an out-of-line virtual destructor after completing the type."
clauses = ["class.dtor", "temp.expl.spec"]
mode = "run"
result = 42
*/
int v;
template<class T> struct S {
  virtual ~S();
};
template<class T> S<T>::~S() { v = 1; }
static_assert(sizeof(S<int>) > 0);
template<> S<int>::~S() { v = 42; }
int main() {
  {
    S<int> s;
  }
  return v;
}
