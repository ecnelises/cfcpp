/* cf-test
purpose = "Destruction destroys the active nontrivial alternative exactly once"
clauses = ["variant.dtor"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  int *p;
  X(int *n) : p(n) {}
  ~X() { ++*p; }
};
int main() {
  int n = 41;
  {
    std::variant<int, X> x(std::in_place_index<1>, &n);
  }
  return n;
}
