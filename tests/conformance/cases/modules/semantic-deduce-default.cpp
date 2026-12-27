/* cf-test
purpose = "Deduce against omitted defaults after import, retaining parameter conversions, dependent values, signed zero and placeholder types."
clauses = ["module.interface", "temp.deduct.type", "temp.type", "temp.arg.nontype", "temp.param"]
mode = "run"
result = 42
units = ["units/semantic_deduce_default.cppm"]
*/
import semantic_deduce_default;

template<class T> constexpr int select(Width<T>) { return 10; }
template<class T> constexpr int select(Tagged<T>) { return 11; }
template<int N> constexpr int select(Grid<N>) { return 12; }
template<class T> constexpr int select(Scaled<T>) { return 4; }
template<class T> constexpr int select(Pointer<T>) { return 5; }
constexpr int select(...) { return 1; }
int other;
static_assert(select(Width<int, 4>{}) == 10 && select(Width<int, 3>{}) == 1);
static_assert(select(Tagged<int, 42u>{}) == 11 && select(Tagged<int, 42>{}) == 1);
static_assert(select(Grid<3, 4, 12>{}) == 12 && select(Grid<3, 4, 15>{}) == 1);
static_assert(select(Grid<3, 5, 15>{}) == 1);
static_assert(select(Scaled<int, 0.0>{}) == 1 && select(Scaled<int, -0.0>{}) == 4);
static_assert(select(Pointer<int, &other>{}) == 1);
int main() {
  return select(Width<double>{}) + select(Tagged<int>{}) + select(Grid<3>{}) +
         select(Scaled<int>{}) + select(Pointer<int>{});
}
