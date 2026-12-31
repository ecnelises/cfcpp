/* cf-test
purpose = "A local dependent array binds its identifier."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  [[maybe_unused]] T v[2] = {arg, 1};
  return v[0];
}
int main() { return f(42); }
