/* cf-test
purpose = "A failed output assignment cannot advance a single-pass input past the failing value."
clauses = ["alg.copy"]
hosted = true
mode = "run"
result = 42
*/
#include <algorithm>
#include <iterator>
#include <sstream>
struct Item {
  int value = 0;
  Item &operator=(int n) {
    if (n == 4) throw n;
    value = n;
    return *this;
  }
};
int main() {
  std::istringstream in("10 4 32");
  Item out[3];
  try {
    std::copy_n(std::istream_iterator<int>(in), 3, out);
  } catch (int e) {
    int value = 0;
    in >> value;
    if (e != 4 || out[1].value || out[2].value) return 1;
    return out[0].value + value;
  }
  return 2;
}
