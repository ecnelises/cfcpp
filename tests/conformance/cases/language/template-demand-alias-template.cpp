/* cf-test
purpose = "Substituting an alias template preserves a pending class specialization."
clauses = ["temp.inst","temp.alias"]
mode = "run"
result = 42
*/
template <class T> struct Check {
  static_assert(sizeof(T) > 10);
};
template <class T> using Alias = Check<T>;
using C = Alias<int>;
int main() {
  C *c = nullptr;
  return c ? 1 : 42;
}
