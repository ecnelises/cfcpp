/* cf-test
purpose = "Require the operations used by a destructor during constant evaluation."
clauses = ["temp.inst", "expr.const"]
mode = "diagnose"
code = "E.template"
*/
template<class T> struct List {
  int &v;
  constexpr ~List() { v += sizeof(T); } // cf-fail
};
struct X;
constexpr int f() {
  int v = 38;
  {
    List<X> l{v};
  }
  return v;
}
static_assert(f() == 42);
struct X {
  int x;
};
int main() { return f(); }
