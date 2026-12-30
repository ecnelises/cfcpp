/* cf-test
purpose = "Select a function template specialization from a deduced function pointer type."
clauses = ["dcl.type.auto.deduct", "over.over"]
mode = "run"
result = 42
*/
#include <initializer_list>
template<class T> T call(T n) { return n + 1; }
int one(int n) { return n + 1; }
int main() {
  auto values = {call, one};
  int result = 40;
  for (auto f : values)
    result = f(result);
  return result;
}
