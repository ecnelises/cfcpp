/* cf-test
purpose = "Ordinary char traits compare bytes as unsigned and keep the high byte distinguishable from EOF."
clauses = ["char.traits.specializations.char","char.traits.require"]
mode = "constexpr"
*/
#include <string>
using Traits=std::char_traits<char>;
constexpr char high=static_cast<char>(-1);
static_assert(Traits::lt('x',high));
static_assert(Traits::to_int_type(high)!=Traits::eof());
static_assert(Traits::not_eof(Traits::eof())!=Traits::eof());
static_assert(Traits::to_char_type(Traits::to_int_type(high))==high);
