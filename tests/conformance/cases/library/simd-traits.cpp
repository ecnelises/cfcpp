/* cf-test
purpose = "Alignment is available for every vector specialization with a vectorizable transfer type."
clauses = ["simd.traits"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <simd>
namespace s = std::simd;
template <class T, class U>
concept Aligned = requires { s::alignment<T, U>::value; };
using V = s::vec<float, 4>;
using Disabled = s::basic_vec<int, void>;
static_assert(Aligned<Disabled, float>);
static_assert(!Aligned<V, bool>);
static_assert(!Aligned<V::mask_type, int>);
static_assert(s::alignment_v<Disabled, double> >= alignof(double));
static_assert(s::alignment_v<V, unsigned char> == alignof(unsigned char));
static_assert(!std::is_destructible_v<Disabled>);
int main() { return 42; }
