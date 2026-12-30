/* cf-test
purpose = "Use a typedef-name to define the specialization of a static member."
clauses = ["temp.expl.spec", "dcl.typedef"]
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
typedef O<int> X;
template<> int X::g() { return 42; }
int main() { return X{}.g(); }
