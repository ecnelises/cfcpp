/* cf-test
purpose = "Bind a definition to an earlier specialization declaration through the same alias."
clauses = ["temp.expl.spec"]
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
template<> int X::f();
template<> int X::f() { return 42; }
int main() { return X{}.f(); }
