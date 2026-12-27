/* cf-test
purpose = "Prefer a better list conversion to a declared parameter over constructing a temporary for a copy constructor."
clauses = ["over.match.ctor", "over.ics.list", "over.ics.rank", "dcl.init.list"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct Sum {
  int n;
  Sum(std::initializer_list<int> values) : n(0) {
    for (int v : values) n += v;
  }
  Sum(const Sum &) = delete;
};
struct Number {
  int n;
  Number(int v) : n(v) {}
  Number(const Number &) = delete;
};
int main() {
  Sum value({10, 11});
  Number n({21});
  return value.n + n.n;
}
