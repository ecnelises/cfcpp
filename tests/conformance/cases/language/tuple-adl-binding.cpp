/* cf-test
purpose = "Each get initializer is evaluated once in ascending index order even when a binding is unused."
clauses = ["dcl.struct.bind","basic.lookup.argdep"]
mode = "run"
result = 42
*/
#include <tuple>
namespace geometry {
struct Point { int n; };
int visits = 0;
template<std::size_t I> int get(Point& p) {
    visits = 10 * visits + I + 1;
    return p.n + I;
}
}
template<> struct std::tuple_size<geometry::Point> : std::integral_constant<std::size_t,2> {};
template<std::size_t I> struct std::tuple_element<I,geometry::Point> { using type=int; };
int main() {
    geometry::Point point{15};
    auto& [x,y] = point;
    return x + x + geometry::visits;
}
