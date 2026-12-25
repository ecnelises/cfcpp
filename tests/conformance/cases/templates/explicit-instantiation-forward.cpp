/* cf-test
purpose = "An extern template declaration can match a forward declaration with only a trailing return type to deduce"
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "accept"
*/
struct Locale {};
template<class T> struct Parts { T value; };
template<class T> auto parts(Locale) -> Parts<T>;
template<class T> auto point(Locale) -> T;
extern template auto parts<char>(Locale) -> Parts<char>;
extern template auto point(Locale) -> char;
extern template auto point(Locale) -> wchar_t;
static_assert(sizeof(parts<char>(Locale{})) == sizeof(char));
