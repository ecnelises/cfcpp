/* cf-test
purpose = "A condition can declare an attributed variable of dependent type."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  if ([[maybe_unused]] T n = arg)
    return n;
  return 1;
}
int main() { return f(42); }
