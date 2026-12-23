/* cf-test
purpose = "Rank inherited initializer-list constructors in the list phase."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <initializer_list>
template <class T> struct Base {
  int n;
  Base(T, T) : n(1) {}
  Base(std::initializer_list<T> v) : n(*v.begin() + v.size()) {}
};
template <class T> struct D : Base<T> {
  using Base<T>::Base;
};
int main() {
  D d{40, 0};
  return d.n;
}
