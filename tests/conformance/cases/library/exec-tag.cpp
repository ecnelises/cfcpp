/* cf-test
purpose = "Extract a sender tag by structured binding"
clauses = ["exec.snd.expos"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Tag {};
struct MySender {
  using sender_concept = sender_tag;
  Tag tag;
  int data;
};
static_assert(std::same_as<tag_of_t<MySender>, Tag>);
int main() { return 42; }
