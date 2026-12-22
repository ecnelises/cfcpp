/* cf-test
purpose = "The UTF string view aliases count code units and search for code unit subsequences."
clauses = ["string.view.cons","string.view.find","char.traits.specializations"]
mode = "constexpr"
*/
#include <string_view>
constexpr std::u8string_view a=u8"𐐷x";
constexpr std::u16string_view b=u"𐐷x";
constexpr std::u32string_view c=U"𐐷x";
static_assert(a.size()==5 && a.find(u8'x')==4);
static_assert(b.size()==3 && b.find(u'x')==2);
static_assert(c.size()==2 && c.find(U'x')==1);
