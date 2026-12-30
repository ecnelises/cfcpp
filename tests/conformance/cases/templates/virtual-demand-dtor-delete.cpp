/* cf-test
purpose = "Deletion via a base pointer uses a specialized overriding destructor."
clauses = ["class.dtor", "expr.delete", "class.virtual"]
mode = "run"
result = 42
*/
int v;
struct Base {
  virtual ~Base() {}
};
template<class T> struct S : Base {
  ~S() override { v = 1; }
};
static_assert(sizeof(S<int>) > 0);
template<> S<int>::~S() { v = 42; }
int main() {
  Base *p = new S<int>;
  delete p;
  return v;
}
