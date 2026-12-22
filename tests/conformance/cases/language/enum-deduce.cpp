/* cf-test
purpose = "An unfixed enum accommodates a successor wider than the preceding unsigned int."
clauses = ["dcl.enum"]
mode = "constexpr"
*/
enum Scale { last = 0xffffffffu, larger };
static_assert(sizeof(Scale) >= 8);
static_assert(static_cast<unsigned long long>(larger) == 4294967296ull);
