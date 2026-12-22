/* cf-test
purpose = "List construction and list emplacement pass the list followed by regular arguments"
clauses = ["variant.mod","variant.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  int x;
  X(std::initializer_list<int> a, int i) : x(a.size() + i) {}
};
int main() {
  std::variant<int, X> v(std::in_place_index<1>, {1, 2, 3}, 39);
  if (std::get<X>(v).x != 42)
    return 1;
  return v.emplace<X>({1, 2}, 40).x;
}
