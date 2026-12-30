/* cf-test
purpose = "Skip a discarded dependent member call when instantiating a function template."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int f(T x) {
  if constexpr (false)
    return x.missing();
  return 42;
}
int main() { return f(1); }
