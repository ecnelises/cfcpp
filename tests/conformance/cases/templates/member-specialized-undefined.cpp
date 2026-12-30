/* cf-test
purpose = "Supply a specialization body for a member with no primary definition."
clauses = ["temp.expl.spec", "temp.mem.func"]
mode = "run"
result = 42
*/
template<class T> struct O {
  int f();
};
using X = O<int>;
template<> int X::f() { return 42; }
int main() { return X{}.f(); }
