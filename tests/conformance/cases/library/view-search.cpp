/* cf-test
purpose = "Fixed-length search includes embedded zeros. Reverse and set searches respect empty sets and position bounds."
clauses = ["string.view.find"]
mode = "constexpr"
*/
#include <string_view>
constexpr std::string_view s{"a\0bbca",6};
static_assert(s.find("\0b",0,2)==1);
static_assert(s.rfind("b",2)==2);
static_assert(s.find_first_of("cb")==2);
static_assert(s.find_last_not_of("ac")==3);
static_assert(s.find_first_not_of("",2)==2);
static_assert(s.find_last_of('\0')==1);
static_assert(s.find_first_of("a",6)==s.npos);
