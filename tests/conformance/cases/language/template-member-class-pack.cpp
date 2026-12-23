/* cf-test
purpose = "Bind a renamed class parameter pack in a separate member definition."
clauses = ["temp.mem.func","temp.variadic"]
mode = "run"
result = 42
*/
template <class... T> struct X {
  int f();
};
template <class... Ts> int X<Ts...>::f() { return sizeof...(Ts) + 40; }
int main() {
  X<int, char> x;
  return x.f();
}
