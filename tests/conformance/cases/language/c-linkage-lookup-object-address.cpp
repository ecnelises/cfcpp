/* cf-test
purpose = "Compare the unqualified and qualified addresses of a single object."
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
int main() {
  if (&n != &b::n)
    return 1;
  return a::n;
}
