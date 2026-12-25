/* cf-test
purpose = "A constrained alias still checks its requires-clause when a written argument is discarded"
clauses = ["temp.alias", "temp.constr.constr"]
mode = "constexpr"
*/
template<class T> requires (sizeof(T) > 1) using Wide = void;
template<class T, class = void> struct Match { static constexpr bool n = false; };
template<class T> struct Match<T, Wide<T>> { static constexpr bool n = true; };
static_assert(!Match<char>::n);
static_assert(Match<int>::n);
