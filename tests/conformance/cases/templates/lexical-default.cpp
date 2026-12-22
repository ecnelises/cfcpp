/* cf-test
purpose = "The declaration's scope supplies a default type argument even when shadowed at the point of use."
clauses = ["temp.param","temp.arg.type"]
mode = "constexpr"
*/
namespace lib {
    using Unit = short;
    template<class T = Unit, class R = T> struct Width {
        static constexpr int value = sizeof(R);
    };
}
using Unit = long long;
static_assert(lib::Width<>::value == sizeof(short));
