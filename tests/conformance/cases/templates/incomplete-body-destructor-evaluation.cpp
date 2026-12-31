/* cf-test
purpose = "Evaluate a template destructor in a constant expression."
clauses = ["temp.inst", "expr.const"]
mode = "run"
result = 42
*/
template<class T> struct List {
  int &v;
  constexpr ~List() { v += sizeof(T); }
};
struct X {
  int x;
};
constexpr int f() {
  int v = 38;
  {
    List<X> l{v};
  }
  return v;
}
static_assert(f() == 42);
int main() { return f(); }
