/* cf-test
purpose = "Specialize an ordinary member function through a type alias."
clauses = ["temp.expl.spec", "temp.mem.func"]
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
template<> int X::f() { return 42; }
int main() { return X{}.f(); }
