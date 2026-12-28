/* cf-test
purpose = "Preserve an agreed preference for distinct conversion functions and keep a sole overload viable."
clauses = ["over.ics.list", "over.ics.rank", "over.best.ics"]
mode = "run"
result = 42
*/
#include <initializer_list>

struct A { operator int() const { return 12; } };
struct B { operator short() const { return 30; } };
int pick(std::initializer_list<int> values) {
  return *values.begin() + *(values.begin() + 1);
}
int pick(std::initializer_list<long>) { return 0; }
int only(std::initializer_list<long> values) {
  return *values.begin() + *(values.begin() + 1);
}

int main() {
  if (pick({A{}, B{}}) != 42 || pick({B{}, A{}}) != 42)
    return 1;
  return only({B{}, A{}});
}
