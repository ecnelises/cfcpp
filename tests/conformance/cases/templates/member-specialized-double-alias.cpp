/* cf-test
purpose = "Resolve an alias to a nested class of an aliased specialization."
clauses = ["temp.expl.spec", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct O {
  int f() { return 1; }
  static int g() { return 2; }
  struct R {
    int f() { return 3; }
    static int g() { return 4; }
  };
};
using X = O<int>;
using Y = X::R;
template<> int Y::f();
template<> int Y::f() { return 42; }
int main() { return Y{}.f(); }
