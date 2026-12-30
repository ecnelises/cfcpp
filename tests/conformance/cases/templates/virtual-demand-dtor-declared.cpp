/* cf-test
purpose = "A primary destructor declaration alone suffices before specialization."
clauses = ["class.dtor", "temp.expl.spec"]
mode = "run"
result = 42
*/
int v;
template<class T> struct S {
  virtual ~S();
};
static_assert(sizeof(S<int>) > 0);
template<> S<int>::~S() { v = 42; }
int main() {
  {
    S<int> s;
  }
  return v;
}
