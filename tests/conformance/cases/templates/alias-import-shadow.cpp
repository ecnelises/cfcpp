/* cf-test
purpose = "A same-named helper at the point of use cannot change a template alias expansion."
clauses = ["temp.alias", "namespace.udecl"]
mode = "constexpr"
*/
namespace gate {
    template<bool> struct Choose {};
    template<> struct Choose<true> { using type = void; };
    template<bool B> using Allow = typename Choose<B>::type;
}
template<bool> struct Choose {};
using gate::Allow;
template<class T, class = void> struct Accept { static constexpr bool value = false; };
template<class T> struct Accept<T, Allow<(sizeof(T) == sizeof(int))>> {
    static constexpr bool value = true;
};
static_assert(Accept<int>::value);
static_assert(!Accept<char>::value);
