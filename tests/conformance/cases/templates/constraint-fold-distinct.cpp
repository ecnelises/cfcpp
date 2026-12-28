/* cf-test
purpose = "Keep nested list expansions, pack queries, separate folds, and non-constraint expressions out of the mixed-pack restriction."
clauses = ["temp.constr.normal", "temp.variadic", "temp.constr.fold", "expr.prim.fold"]
years = [26]
mode = "run"
result = 42
*/
template<class... Ts> concept Two = sizeof...(Ts) == 2;
template<class... Ts> concept Always = true;
template<class T> concept Four = sizeof(T) == 4;
template<int N> concept Twice = N == 2;
template<class T, template<class...> concept C> struct Pack {};
template<class T, template<class> concept C> struct Item {};
template<class T, template<int> concept C> struct Count {};

template<class... Ts, template<class...> concept... Cs>
requires (Cs<Ts...> && ...)
constexpr int nested(Pack<Ts, Cs>...) { return 10; }
template<class... Ts, template<int> concept... Cs>
requires (Cs<sizeof...(Ts)> && ...)
constexpr int query(Count<Ts, Cs>...) { return 11; }
template<class... Ts, template<class> concept... Cs>
requires ((Cs<int> && ...) && ... && (sizeof(Ts) == 4))
constexpr int separate(Item<Ts, Cs>...) { return 21; }
template<class... Ts, template<class> concept... Cs>
constexpr bool ordinary(Item<Ts, Cs>...) { return (Cs<Ts> && ...); }
static_assert(ordinary(Item<int, Four>{}) && !ordinary(Item<char, Four>{}));
int main() {
  return nested(Pack<int, Two>{}, Pack<double, Always>{}) +
         query(Count<int, Twice>{}, Count<char, Twice>{}) +
         separate(Item<int, Four>{});
}
