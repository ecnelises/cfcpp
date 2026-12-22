/* cf-test
purpose = "An earlier scoped enumerator has the underlying type before the closing brace."
clauses = ["dcl.enum"]
mode = "constexpr"
*/
enum class Mask : unsigned short {
    low = 1,
    medium = low << 3,
    high = Mask::medium * 2,
    all = low | medium | high,
};
static_assert(static_cast<unsigned>(Mask::all) == 25);
