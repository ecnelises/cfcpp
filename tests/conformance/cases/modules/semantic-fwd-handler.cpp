/* cf-test
purpose = "Match a dependent exception predicate even when the definition contains an exception handler."
clauses = ["temp.over.link", "temp.inst", "module.import", "except.spec"]
units = ["units/semantic_fwd_handler.cppm"]
mode = "run"
result = 42
*/
import semantic_fwd_handler;
int g() { return f(42); }
template<class U> int f(U x) noexcept(sizeof(U) > 1) {
  try {
    return x;
  } catch (...) {
    return 0;
  }
}
int main() { return g(); }
