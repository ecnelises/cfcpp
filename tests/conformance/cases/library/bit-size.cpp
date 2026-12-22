/* cf-test
purpose = "Mismatched representation sizes prevent overload participation."
clauses = ["bit.cast"]
mode = "constexpr"
*/
#include <bit>
template <class T> concept Fits = requires(T x) { std::bit_cast<unsigned>(x); };
static_assert(Fits<float> && !Fits<double>);
