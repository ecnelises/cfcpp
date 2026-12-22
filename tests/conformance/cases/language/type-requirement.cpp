/* cf-test
purpose = "An invalid dependent type requirement makes the requires-expression false."
clauses = ["expr.prim.req"]
mode = "constexpr"
*/
template<class T> concept Named = requires { typename T::value_type; };
struct Good { using value_type = int; };
struct Bad {};
static_assert(Named<Good> && !Named<Bad> && !Named<int>);
