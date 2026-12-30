#include <initializer_list>

using List = std::initializer_list<int>;
constexpr List saved = {17, 19, 6};
constexpr List empty = {};
static_assert(saved.size() == 3 && saved.end() - saved.begin() == 3);
static_assert(saved.begin()[1] == 19);
static_assert(empty.size() == 0 && empty.begin() == empty.end());

int sum(List values);
List read_saved();
#ifdef PROVIDER
int sum(List values) {
  int n = 0;
  for (int i : values)
    n += i;
  return n;
}
List read_saved() { return saved; }
#else
int main() {
  auto a = {19, 20, 3};
  List two{15, 27};
  if (a.size() != 3 || a.end() != a.begin() + 3 || sum(a) != 42)
    return 1;
  if (sum({}) || sum(two) != 42 || sum({12, 13, 17}) != 42)
    return 2;
  auto other = read_saved();
  if (other.size() != 3 || other.end() - other.begin() != 3)
    return 3;
  return sum(other);
}
#endif
