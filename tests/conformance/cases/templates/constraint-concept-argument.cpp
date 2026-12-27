/* cf-test
purpose = "Substitute a named concept argument before normalizing its use in another concept, retaining its original atomic constraints."
clauses = ["temp.constr.normal", "temp.constr.order", "temp.constr.atomic", "temp.arg.template"]
mode = "run"
years = [26]
result = 42
*/
template<class T> concept Sized = sizeof(T) > 0;
template<class T> concept Small = Sized<T> && sizeof(T) <= 4;
template<class T, template<class> concept C> concept Apply = C<T>;
template<class U, template<class> concept P> concept Forward = Apply<U, P>;
template<class T> requires Forward<T, Sized>
constexpr int select(T) { return 1; }
template<class U> requires Small<U>
constexpr int select(U) { return 21; }
template<class T> requires Sized<T>
constexpr int rank(T) { return 1; }
template<class U> requires Apply<U, Small>
constexpr int rank(U) { return 21; }
static_assert(select(0) == 21 && select(0.0) == 1);
static_assert(rank(0) == 21 && rank(0.0) == 1);
int main() { return select(0) + rank(0); }
