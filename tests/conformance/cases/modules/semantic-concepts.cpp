/* cf-test
purpose = "Preserve simple DependentValue concepts (sizeof, alignof, sizeof..., defaults, NTTP comparisons, and using-declarations) across semantic modules."
clauses = ["temp.concept", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_concepts.cppm"]
*/
import semantic_concepts;

static_assert(Wide<int> && !Wide<char>);
static_assert(Positive<5> && !Positive<0> && !Positive<-1>);
static_assert(AtLeast<int> && !AtLeast<short> && AtLeast<short, 2>);
static_assert(NonEmptyWide<int, char> && !NonEmptyWide<int> &&
              !NonEmptyWide<char, int>);
static_assert(Aligned4<int> && !Aligned4<char>);

template <Wide T> constexpr int measure() { return int(sizeof(T)); }

template <class T>
requires Positive<int(sizeof(T))>
constexpr int positive_size() {
  return int(sizeof(T));
}

static_assert(measure<int>() == int(sizeof(int)));
static_assert(positive_size<char>() == 1);

int main() {
  Wide auto w = 42;
  if (measure<int>() < 4 || positive_size<char>() != 1)
    return 1;
  return pick_value(w);
}
