/* cf-test
purpose = "Specialize a static member function through a type alias."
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
template<> int X::g() { return 42; }
int main() { return X{}.g(); }
