/* cf-test
purpose = "The reference and pointer overloads of any_cast designate the same stored value"
clauses = ["any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 1;
  std::any_cast<int &>(a) = 42;
  return *std::any_cast<int>(&a);
}
