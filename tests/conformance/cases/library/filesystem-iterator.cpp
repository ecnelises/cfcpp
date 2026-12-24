/* cf-test
purpose = "Traverse repeated separators, the root directory and a trailing empty filename in both directions."
clauses = ["fs.path.itr"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <iterator>
using P = std::filesystem::path;
static_assert(std::bidirectional_iterator<P::iterator>);
int main() {
  P p = "/usr//local/bin/";
  const char *expected[] = {"/", "usr", "local", "bin", ""};
  int i = 0;
  for (const auto &e : p)
    if (i == 5 || e != expected[i++])
      return 1;
  if (i != 5)
    return 2;
  auto it = p.end();
  while (it != p.begin())
    if (*--it != expected[--i])
      return 3;
  return i == 0 ? 42 : 4;
}
