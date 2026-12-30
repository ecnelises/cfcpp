/* cf-test
purpose = "Declaring a derived type does not select the destructor body."
clauses = ["class.dtor", "class.derived"]
mode = "run"
result = 42
*/
int v;
template<class T> struct S {
  virtual ~S() { v = 1; }
};
struct D : S<int> {};
template<> S<int>::~S() { v = 42; }
int main() {
  {
    S<int> s;
  }
  return v;
}
