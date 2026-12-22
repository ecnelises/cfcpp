/* cf-test
purpose = "Bytewise transfer of a trivially copyable pointer preserves its value and permits dereference"
clauses = ["cstring.syn","basic.types"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
int main() {
  int x = 42;
  int *a = &x;
  int *b = nullptr;
  std::memcpy(&b, &a, sizeof a);
  return *b;
}
