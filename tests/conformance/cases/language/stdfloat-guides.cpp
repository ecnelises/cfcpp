/* cf-test
purpose = "Order deduction guides using the same floating conversion rules as function overloads."
clauses = ["over.match.class.deduct", "over.ics.rank"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdfloat>
#include <type_traits>
template <class T> struct Box {
  T value;
};
Box(float) -> Box<float>;
Box(double) -> Box<double>;
static_assert(std::is_same_v<decltype(Box{1.f32}), Box<float>>);
static_assert(std::is_same_v<decltype(Box{1.f64}), Box<double>>);
int main() {
  Box x{40.f32};
  Box y{2.f64};
  return int(x.value + y.value);
}
