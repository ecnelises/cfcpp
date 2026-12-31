/* cf-test
purpose = "Bind an attributed loop variable for the condition and iteration expression."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  for ([[maybe_unused]] T v = arg; v > 0; --v)
    return v;
  return 1;
}
int main() { return f(42); }
