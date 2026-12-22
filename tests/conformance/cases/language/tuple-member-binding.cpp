/* cf-test
purpose = "A member get template with a constant first parameter has priority over an associated free function."
clauses = ["dcl.struct.bind","class.member.lookup"]
mode = "run"
result = 42
*/
#include <tuple>
struct Coordinates {
    int y, x;
    template<std::size_t I> constexpr int& get() & {
        if constexpr (I == 0) return x;
        else return y;
    }
};
template<std::size_t I> int get(Coordinates&) { return 0; }
template<> struct std::tuple_size<Coordinates> : std::integral_constant<std::size_t,2> {};
template<std::size_t I> struct std::tuple_element<I,Coordinates> { using type=int; };
int main() {
    Coordinates p{6,36};
    auto& [x,y] = p;
    x += y;
    return p.x;
}
