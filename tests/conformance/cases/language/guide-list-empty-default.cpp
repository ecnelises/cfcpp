/* cf-test
purpose = "Prefer default construction over an empty initializer list."
clauses = ["over.match.class.deduct","over.match.list","temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
template <class T = int> struct X {
  int n;
  X() : n(42) {}
  X(std::initializer_list<T>) : n(0) {}
};
int main() {
  X x{};
  return x.n;
}
