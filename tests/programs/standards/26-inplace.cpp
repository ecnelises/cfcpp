#include <algorithm>
#include <inplace_vector>
int main() {
  std::inplace_vector<int, 4> values{2, 42};
  values.push_back(3);
  std::ranges::sort(values);
  return values.back();
}
