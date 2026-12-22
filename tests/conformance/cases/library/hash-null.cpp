/* cf-test
purpose = "A null pointer literal is a hashable key independent of the spelling of its type"
clauses = ["unord.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  return std::hash<std::nullptr_t>{}(nullptr) ==
                 std::hash<decltype(nullptr)>{}(nullptr)
             ? 42
             : 0;
}
