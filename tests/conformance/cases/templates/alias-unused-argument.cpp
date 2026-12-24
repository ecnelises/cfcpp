/* cf-test
purpose = "Substitute unused dependent alias arguments after deducing partial specialization parameters"
clauses = ["temp.alias", "temp.deduct.type"]
mode = "constexpr"
*/
template <class...> using Discard = void;
template <class T, class = void> struct Referenceable {
  static constexpr bool value = false;
};
template <class T> struct Referenceable<T, Discard<T &>> {
  static constexpr bool value = true;
};
struct Incomplete;
static_assert(Referenceable<Incomplete>::value);
static_assert(!Referenceable<const void>::value);

template <class T, class> using First = T;
template <class, class> struct Match {
  static constexpr bool value = false;
};
template <class U, class T> struct Match<First<U *, typename T::type>, T> {
  static constexpr bool value = true;
};
struct WithType {
  using type = int;
};
static_assert(Match<int *, WithType>::value);
static_assert(!Match<int *, Incomplete>::value);
static_assert(!Match<int, WithType>::value);
