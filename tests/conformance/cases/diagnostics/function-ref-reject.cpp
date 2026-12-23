/* cf-test
purpose = "Rebinding a view to an arbitrary callable is a deleted assignment"
clauses = ["func.wrap.ref.ctor"]
mode = "diagnose"
years = [26]
code = "E.overload.deleted"
*/
#include <functional>
struct T {
  int operator()() { return 42; }
};
int a() { return 6; }
int main() {
  std::function_ref<int()> r = &a;
  T t;
  r = t; // cf-fail
  return 1;
}
