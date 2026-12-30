/* cf-test
purpose = "Declare then define a nested static member specialization through an alias."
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
using X = O<int>::R;
template<> int X::g();
template<> int X::g() { return 42; }
int main() { return X{}.g(); }
