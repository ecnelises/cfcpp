/* cf-test
purpose = "Declare a new class in a different namespace from an imported class."
clauses = ["module.unit", "basic.link"]
units = ["units/attach_cross_nsown.cppm"]
mode = "run"
result = 42
*/
import attach_cross_nsown;
namespace local {
struct A {
  int x;
  int y;
};
} // namespace local
int main() { return local::A{1, 42}.y; }
