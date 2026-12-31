/* cf-test
purpose = "The initializer can introduce its own capture and scope."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  [[maybe_unused]] auto f = [arg]() { return arg; };
  return f();
}
int main() { return f(42); }
