/* cf-test
purpose = "Avoid a dependent error in the replaced primary destructor."
clauses = ["class.dtor", "temp.inst"]
mode = "run"
result = 42
*/
int v;
template<class T> struct S {
  virtual ~S() { v = T::k; }
};
static_assert(sizeof(S<int>) > 0);
template<> S<int>::~S() { v = 42; }
int main() {
  {
    S<int> s;
  }
  return v;
}
