/* cf-test
purpose = "In a structured binding condition the decision conversion is sequenced before any get, even when false."
clauses = ["stmt.pre","dcl.struct.bind","stmt.if"]
mode = "run"
result = 42
years = [26]
*/
#include <tuple>
struct Probe {
    int log;
    explicit operator bool() { log = 4; return false; }
    template<std::size_t I> int get() & {
        log = 10 * log + I + 2;
        return log;
    }
};
template<> struct std::tuple_size<Probe> : std::integral_constant<std::size_t,1> {};
template<> struct std::tuple_element<0,Probe> { using type = int; };
int main() {
    Probe p{0};
    if (auto& [value] = p)
        return 1;
    else
        return value;
}
