/* cf-test
purpose = "Verify single-pass input and output iterator concepts and trivial input copies."
clauses = ["istreambuf.iterator","ostreambuf.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <streambuf>
using In = std::istreambuf_iterator<char>;
using Out = std::ostreambuf_iterator<char>;
static_assert(std::is_trivially_copy_constructible_v<In>);
static_assert(std::is_trivially_destructible_v<In>);
static_assert(std::input_iterator<In>);
static_assert(std::output_iterator<Out, char>);
int main() {
  In e;
  return e == std::default_sentinel ? 42 : 0;
}
