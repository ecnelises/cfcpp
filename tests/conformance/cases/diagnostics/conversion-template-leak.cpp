/* cf-test
purpose = "A previously instantiated conversion cannot enter overload resolution for a different target"
clauses = ["temp.deduct.conv","over.match.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
#include <type_traits>
struct X {
  template <class T>
    requires std::is_same_v<T, int>
  operator T() const {
    return 42;
  }
};
int main() {
  int i = X{};
  double d = X{}; // cf-fail
  return i;
}
