/* cf-test
purpose = "type_index agrees with the RTTI hash and compares equivalent to itself"
clauses = ["type.index"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <typeindex>
int main() {
  std::type_index t = typeid(int);
  return std::hash<std::type_index>{}(t) == t.hash_code() && (t <=> t) == 0 ? 42
                                                                            : 1;
}
