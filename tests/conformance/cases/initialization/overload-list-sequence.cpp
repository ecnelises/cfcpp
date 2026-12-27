/* cf-test
purpose = "Compare the final conversion of the same conversion function for list elements, arrays and nested lists."
clauses = ["over.ics.list", "over.ics.rank", "over.best.ics"]
mode = "run"
result = 42
*/
#include <initializer_list>

struct Source {
  int n;
  operator int() const { return n; }
};

int choose(std::initializer_list<long>) { return 0; }
int choose(std::initializer_list<int> items) { return *items.begin(); }
int nested(std::initializer_list<std::initializer_list<int>> items) {
  return *items.begin()->begin();
}
int nested(std::initializer_list<std::initializer_list<long>>) { return 0; }
int array(const long (&)[2]) { return 0; }
int array(const int (&items)[2]) { return items[1]; }

int main() {
  if (choose({Source{3}, Source{7}}) != 3)
    return 1;
  if (nested({{Source{4}}, {Source{8}}}) != 4)
    return 2;
  return array({Source{12}, Source{42}});
}
