/* cf-test
purpose = "A conditional preserves identical prvalue types and cv-unifies lvalues."
clauses = ["expr.cond","dcl.type.decltype"]
mode = "constexpr"
*/
#include <type_traits>
enum Color { red, blue };
static_assert(std::is_same_v<decltype(true ? red : blue), Color>);
static_assert(std::is_same_v<decltype(true ? true : false), bool>);
int x;
const int y = 42;
static_assert(std::is_same_v<decltype(false ? x : y), const int &>);
static_assert(std::is_same_v<decltype(false ? &y : &x), const int *>);
