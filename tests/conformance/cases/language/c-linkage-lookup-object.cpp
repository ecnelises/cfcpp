/* cf-test
purpose = "Read the object through two using-directives."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int n;
}
namespace b {
extern "C" {
int n = 42;
}
} // namespace b
using namespace a;
using namespace b;
int main() { return n; }
