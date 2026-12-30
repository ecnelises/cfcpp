/* cf-test
purpose = "Match a declared specialization using an intervening class qualifier."
clauses = ["temp.expl.spec", "class.static.mfct"]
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
template<> int X::R::g();
template<> int X::R::g() { return 42; }
int main() { return X::R{}.g(); }
