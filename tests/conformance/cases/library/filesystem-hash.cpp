/* cf-test
purpose = "Use standard hashing for keys with equivalent native representations."
clauses = ["fs.path.hash", "fs.path.compare"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <filesystem>
#include <unordered_set>
int main() {
  using P = std::filesystem::path;
  std::unordered_set<P> s;
  s.emplace("a///b");
  s.emplace("a/b");
  s.emplace("a/b/");
  if (s.size() != 2 || !s.contains(P("a//b")))
    return 1;
  return std::hash<P>{}(P("x/y")) == std::filesystem::hash_value(P("x/y")) ? 42
                                                                           : 2;
}
