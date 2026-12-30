/* cf-test
purpose = "Preserve the static function designation without a typedef-name."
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
template<> int O<int>::g();
template<> int O<int>::g() { return 42; }
int main() { return O<int>{}.g(); }
