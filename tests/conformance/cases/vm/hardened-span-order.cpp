/* cf-test
purpose = "Check a dynamic range size before calling a user-defined data function."
clauses = ["structure.specifications", "span.cons"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <span>
int main() {
  struct R {
    int items[2]{};
    int *begin() { return items; }
    int *end() { return items + 2; }
    int *data() {
      __builtin_trap();
      return items;
    }
    unsigned size() { return 2; }
  } r;
  std::span<int, 3> s(r); // cf-fail
}
