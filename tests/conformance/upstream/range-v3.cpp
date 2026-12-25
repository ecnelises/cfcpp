#include <range/v3/view/transform.hpp>
int main() {
  int input[] = {21};
  auto doubled = input | ranges::views::transform([](int x) { return 2 * x; });
  return *doubled.begin() == 42 ? 0 : 1;
}
