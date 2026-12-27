/* cf-test
purpose = "Deduction with an omitted reference default compares the referred-to objects even when their values agree."
clauses = ["temp.deduct.type", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
int left = 7, right = 7;
template<class T, int &R = left> struct Fixed {};
template<class T, auto &R = left> struct Auto {};
template<class T, decltype(auto) R = (left)> struct Decltype {};
template<class T> constexpr int pick(Fixed<T>) { return 10; }
template<class T> constexpr int pick(Auto<T>) { return 11; }
template<class T> constexpr int pick(Decltype<T>) { return 21; }
constexpr int pick(...) { return 1; }
static_assert(pick(Fixed<int, right>{}) == 1);
static_assert(pick(Auto<int, right>{}) == 1);
static_assert(pick(Decltype<int, (right)>{}) == 1);
int main() {
  return pick(Fixed<int>{}) + pick(Auto<int, left>{}) +
         pick(Decltype<int, (left)>{});
}
