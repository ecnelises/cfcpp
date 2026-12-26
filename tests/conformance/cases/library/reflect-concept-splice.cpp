/* cf-test
purpose = "Support C++26 concept splices (template [:r:]<Args>) in constant expressions, if constexpr, requires clauses, and runtime expressions."
clauses = ["expr.prim.splice", "temp.names", "temp.constr"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
#include <type_traits>

template <class T>
concept IsInt = sizeof(T) == sizeof(int) && !std::is_same_v<T, float>;
template <class T, int Limit> concept Fits = sizeof(T) <= Limit;

template <auto C, class T>
requires template [:C:]<T>
constexpr int pick_value(T) {
  return 10;
}

template <auto C, class T>
constexpr int branch_score(T) {
  if constexpr (template [:C:]<T>)
    return 12;
  else
    return 2;
}

constexpr int check_all() {
  constexpr auto r_int = ^^IsInt;
  constexpr auto r_fits = ^^Fits;
  int score = 0;
  if (template [:r_int:]<int>)
    score += 5;
  if (!template [:r_int:]<double>)
    score += 5;
  if (template [:r_fits:]<short, 4> && !template [:r_fits:]<double, 4>)
    score += 8;
  score += pick_value<r_int>(0);
  score += branch_score<r_int>(0);
  score += branch_score<r_int>(3.14);
  return score;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
