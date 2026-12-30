/* cf-test
purpose = "Repeat the specialization declarator through a typedef-name."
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
template<> int X::f();
template<> int X::f() { return 42; }
int main() { return X{}.f(); }
