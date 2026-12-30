/* cf-test
purpose = "Retain matching for a written class template-id and nested member."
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
template<> int O<int>::R::f();
template<> int O<int>::R::f() { return 42; }
int main() { return O<int>::R{}.f(); }
