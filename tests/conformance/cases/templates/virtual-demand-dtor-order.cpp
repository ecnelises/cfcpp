/* cf-test
purpose = "Define the virtual destructor primary after a size query."
clauses = ["class.dtor", "temp.point"]
mode = "run"
result = 42
*/
int v;
template<class T> struct S {
  virtual ~S();
};
static_assert(sizeof(S<int>) > 0);
template<class T> S<T>::~S() { v = 1; }
template<> S<int>::~S() { v = 42; }
int main() {
  {
    S<int> s;
  }
  return v;
}
