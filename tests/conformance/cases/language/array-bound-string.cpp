/* cf-test
purpose = "Include the terminator when an array bound is deduced from a braced string"
clauses = ["dcl.init.string", "dcl.init.aggr"]
mode = "run"
result = 42
*/
using Text = const char[];
constexpr Text data{"abc"};
static_assert(sizeof(data) == 4);
int main() {
  Text word{"*"};
  return word[0] + word[1];
}
