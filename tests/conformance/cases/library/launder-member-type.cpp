/* cf-test
purpose = "Accept an incomplete class pointer without requiring its layout at the call."
clauses = ["ptr.launder", "basic.compound"]
mode = "accept"
*/
#include <new>
struct X;
constexpr auto rebound(X* p) { return std::launder(p); }
