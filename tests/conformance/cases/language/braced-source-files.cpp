/* cf-test
purpose = "Move a map of source files initialized by a single braced key and value into its owner."
clauses = ["over.match.list", "map.cons"]
mode = "run"
result = 42
*/
#include <map>
#include <string>
#include <utility>

struct Project {
  using Files = std::map<std::string, std::string, std::less<>>;
  Files files;
  explicit Project(Files sources) : files(std::move(sources)) {}
};
int main() {
  Project project({{"main.cpp", "return 42;"}});
  auto first = project.files.begin();
  return first->first == "main.cpp" && first->second == "return 42;" ? 42 : 1;
}
