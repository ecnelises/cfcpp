/* cf-test
purpose = "The number of elements in a structured binding pack excludes leading and trailing non-pack bindings."
clauses = ["dcl.struct.bind","temp.variadic"]
mode = "constexpr"
years = [26]
*/
struct Trio { int a, b, c; };
template<class T> constexpr int total(T item) {
    auto [first, ...middle, last] = item;
    return first + (0 + ... + middle) + last + sizeof...(middle);
}
static_assert(total(Trio{1, 2, 3}) == 7);
