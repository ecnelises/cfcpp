/* cf-test
purpose = "A borrowed view requires a callable at construction"
clauses = ["func.wrap.ref.ctor"]
mode = "diagnose"
years = [26]
code = "E.overload.none"
*/
#include <functional>
int main() {
  std::function_ref<int()> f; // cf-fail
  return 0;
}
