/* cf-test
purpose = "The inline string view literal namespace provides correctly sized views in each encoding."
clauses = ["string.view.literals","namespace.def"]
mode = "constexpr"
*/
#include <string_view>
using namespace std::literals;
static_assert("a\0b"sv.size()==3);
static_assert(u8"𐐷"sv.size()==4);
static_assert(u"𐐷"sv.size()==2);
static_assert(U"𐐷"sv.size()==1);
