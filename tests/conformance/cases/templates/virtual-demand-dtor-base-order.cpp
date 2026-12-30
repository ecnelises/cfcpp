/* cf-test
purpose = "Retain the specialized base destructor after completing a derived type."
clauses = ["class.dtor", "temp.inst"]
mode = "run"
result = 42
*/
int v;
template<class T> struct S {
  virtual ~S();
};
struct D : S<int> {};
template<class T> S<T>::~S() { v = 1; }
template<> S<int>::~S() { v = 42; }
int main() {
  {
    S<int> s;
  }
  return v;
}
