/* cf-test
purpose = "Value-initialize a scalar when the initializer expression pack is empty."
clauses = ["temp.variadic","dcl.ambig.res"]
mode = "run"
result = 42
*/
template <class... A> int f(A... args) {
  int i(args...);
  return i;
}
int main() { return f() + f(42); }
