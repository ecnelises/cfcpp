/* cf-test
purpose = "Delete a derived object using a virtual constexpr destructor."
clauses = ["expr.const", "expr.delete", "class.dtor"]
mode = "run"
result = 42
*/
struct Base {
  int &n;
  constexpr Base(int &i) : n(i) {}
  virtual constexpr ~Base() {}
};
template<class T> struct D : Base {
  constexpr D(int &i) : Base(i) {}
  constexpr ~D() override { n = 42; }
};
constexpr int test() {
  int v = 0;
  Base *p = new D<int>(v);
  delete p;
  return v;
}
static_assert(test() == 42);
int main() { return test(); }
