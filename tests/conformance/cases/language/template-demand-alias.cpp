/* cf-test
purpose = "Naming an unused specialization does not instantiate its failing class body."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct Check {
  static_assert(sizeof(T) > 10);
};
using C = Check<int>;
int main() { return 42; }
