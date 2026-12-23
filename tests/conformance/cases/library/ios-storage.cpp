/* cf-test
purpose = "Keep iword and pword state across access to larger indices."
clauses = ["ios.base.storage"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  std::ios s(nullptr);
  int i = std::ios::xalloc();
  int j = i;
  for (int k = 0; k < 41; ++k)
    j = std::ios::xalloc();
  if (j <= i || s.iword(i) != 0 || s.pword(j) != nullptr)
    return 1;
  int val = 39;
  s.iword(i) = 3;
  s.pword(j) = &val;
  s.iword(j) = 42;
  return *static_cast<int *>(s.pword(j)) + s.iword(i);
}
