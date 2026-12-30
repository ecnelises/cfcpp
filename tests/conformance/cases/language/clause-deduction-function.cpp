/* cf-test
purpose = "Select a function overload after deducing a pointer type from a second element."
clauses = ["dcl.type.auto.deduct", "over.over"]
mode = "run"
result = 42
*/
#include <initializer_list>
int call(int n) { return n + 1; }
int call(int, int) { return 0; }
int one(int n) { return n + 1; }
int main() {
  auto values = {call, one};
  int result = 40;
  for (auto f : values)
    result = f(result);
  return result;
}
