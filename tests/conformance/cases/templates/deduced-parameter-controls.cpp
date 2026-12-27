/* cf-test
purpose = "Check dependent parameter types and a const member function pointer with explicit template heads."
clauses = ["dcl.fct", "temp.deduct.call", "basic.scope.param"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  int answer() const { return 42; }
};
template<class T> int add(T a, decltype(a.n) b) { return a.n + b; }
template<class T> int read(T &value, int (&items)[sizeof(value)]) {
  return items[0];
}
template<class T> int call(T (Value::*member)() const) {
  return (Value{}.*member)();
}
int main() {
  int value = 0;
  int items[sizeof(value)] = {42};
  if (add(Value{40}, 2) != 42 || read(value, items) != 42)
    return 1;
  return call(&Value::answer);
}
