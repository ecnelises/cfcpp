/* cf-test
purpose = "Select the const overload without affecting the non-const function."
clauses = ["temp.expl.spec", "temp.mem.func"]
mode = "run"
result = 42
*/
template<class T> struct O {
  int f() { return 1; }
  int f() const { return 2; }
};
using X = O<int>;
template<> int X::f() const { return 41; }
int main() {
  const X a{};
  return a.f() + X{}.f();
}
