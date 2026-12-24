/* cf-test
purpose = "Clean up the result object when a throwing postcondition handler exits the function."
clauses = ["dcl.contract.func", "basic.contract.eval", "except.ctor"]
mode = "run"
result = 42
years = [26]
*/
#include <contracts>
int n;
struct T {
  int v;
  T(int v) : v(v) {}
  ~T() { n += v; }
  T(const T &) = delete;
};
void handle_contract_violation(const std::contracts::contract_violation &v) {
  throw int(v.kind());
}
T f() post(r : r.v < 0) {
  T t(1);
  try {
    return T(39);
  } catch (...) {
    n = 1000;
    throw;
  }
}
int main() {
  try {
    T t = f();
  } catch (int i) {
    return n + i;
  }
  return 0;
}
