/* cf-test
purpose = "Reject negative or unrepresentable coordinates before converting to a narrow index type."
clauses = ["mdspan.mdspan.members"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <mdspan>
using namespace std;
int main() {
  int raw[6]{};
  mdspan<int, extents<unsigned char, 2, 3>> v(raw);
  try {
    v.at(1, 258) = 5;
    return 1;
  } catch (const out_of_range &) {
  }
  try {
    v.at(array<int, 2>{-1, 0}) = 1;
    return 2;
  } catch (const out_of_range &) {
  }
  v.at(1, 2) = 42;
  return v.at(array<long, 2>{1, 2});
}
