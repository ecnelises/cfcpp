/* cf-test
purpose = "A null operand or mismatched type gives a null pointer without throwing"
clauses = ["any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 42;
  return !std::any_cast<double>(&a) &&
                 !std::any_cast<int>(static_cast<std::any *>(nullptr))
             ? std::any_cast<int>(a)
             : 0;
}
