/* cf-test
purpose = "Expand alias chains and defaults in the parameter mapping of an atomic constraint before subsumption."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.alias", "temp.constr.normal"]
mode = "run"
result = 42
*/
namespace traits {
template<class X> using Ptr = X *;
template<class X, class Y = Ptr<X>> using Other = Y;
template<class X> using Id = X;
using Number = int;
}
template<class T> concept Object = sizeof(T) > 0;
template<class T, class U = traits::Other<T>>
concept Reach = Object<U> && (sizeof(T) >= 1);
template<class T> concept Stronger = Reach<traits::Id<T>> && Object<traits::Number>;
template<class T> requires (Object<T *> && Object<int>)
constexpr int select(T) { return 1; }
template<class U> requires Stronger<U>
constexpr int select(U) { return 42; }
static_assert(select(0) == 42);
static_assert(select(0.0) == 42);
int main() { return select('x'); }
