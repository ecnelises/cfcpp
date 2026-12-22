/* cf-test
purpose = "Copy assignment preserves the destination when construction of the new value throws"
clauses = ["any.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
struct X {
  X() = default;
  X(const X &) { throw 1; }
};
int main() {
  std::any a = 42, b(std::in_place_type<X>);
  try {
    a = b;
  } catch (int) {
    return std::any_cast<int>(a);
  }
  return 2;
}
