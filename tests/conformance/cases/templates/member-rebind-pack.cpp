/* cf-test
purpose = "An out-of-class definition can rename the parameter pack used in a member signature and body."
clauses = ["temp.local", "temp.mem", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... Args> struct Collect { int sum(Args... values); };
template<class... Ts> int Collect<Ts...>::sum(Ts... values) {
  return (values + ...) + sizeof...(Ts);
}
int main() { Collect<int, int> c; return c.sum(19, 21); }
