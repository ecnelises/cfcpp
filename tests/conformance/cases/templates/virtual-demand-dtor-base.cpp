/* cf-test
purpose = "Construct a base with an out-of-line specialized destructor."
clauses = ["class.dtor", "temp.inst"]
mode = "run"
result = 42
*/
int v;
template<class T> struct S {
  virtual ~S();
};
template<class T> S<T>::~S() { v = 1; }
struct D : S<int> {};
template<> S<int>::~S() { v = 42; }
int main() {
  {
    S<int> s;
  }
  return v;
}
