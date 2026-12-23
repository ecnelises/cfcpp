/* cf-test
purpose = "Preserve the visible character distance and permit a wide zero."
clauses = ["string.accessors","string.iterators"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::u32string a = U"abc";
  a[a.size()] = 0;
  return a.end() - a.begin() == 3 && &a[a.size()] - a.data() == 3 ? 42 : 1;
}
