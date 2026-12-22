/* cf-test
purpose = "Conjunctions and disjunctions avoid instantiating an unneeded class definition"
clauses = ["temp.constr.op"]
mode = "run"
result = 42
*/
template <class T> struct Error {
  static_assert(sizeof(T) == 99);
  static constexpr bool value = true;
};
template <class T>
concept Any = true || Error<T>::value;
template <class T>
concept None = false && Error<T>::value;
static_assert(Any<int> && !None<int>);
int main() { return 42; }
