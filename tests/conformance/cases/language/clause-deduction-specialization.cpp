/* cf-test
purpose = "Preserve deduction from explicitly specialized function addresses."
clauses = ["dcl.type.auto.deduct", "over.over"]
mode = "run"
result = 42
*/
#include <initializer_list>
template<class T> T plus_one(T x) { return x + 1; }
int main() {
  auto items = {plus_one<int>, &plus_one<int>};
  return items.begin()[1](41);
}
