/* cf-test
purpose = "Preserve the nested class suffix after an aliased enclosing specialization."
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
template<> int X::R::f() { return 42; }
int main() { return X::R{}.f(); }
