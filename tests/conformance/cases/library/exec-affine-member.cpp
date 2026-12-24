/* cf-test
purpose = "Prefer the member customization"
clauses = ["exec.affine"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
struct S {
  using sender_concept = sender_tag;
  auto affine() && { return just(42); }
};
int main() { return std::get<0>(*sync_wait(affine(S{}))); }
