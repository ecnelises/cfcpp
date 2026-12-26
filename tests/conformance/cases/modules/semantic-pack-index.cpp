/* cf-test
purpose = "Support C++26 pack indexing in semantic modules"
clauses = ["module.interface", "temp.variadic", "dcl.type.pack.index"]
mode = "run"
result = 0
years = [26]
units = ["units/semantic_pack_index.cppm"]
*/
#include <type_traits>
import semantic_pack_index;

static_assert(nth_v<0, 10, 20, 32> == 10);
static_assert(nth_v<2, 10, 20, 32> == 32);
static_assert(first_plus_last<10, 99, 32>() == 42);
static_assert(FirstLast<10, 99, 32>::first == 10);
static_assert(FirstLast<10, 99, 32>::last == 32);

static_assert(std::is_same_v<At<0, int, double, char>, int>);
static_assert(std::is_same_v<At<2, int, double, char>, char>);
static_assert(std::is_same_v<PairHead<int, char, double>::first, int>);
static_assert(std::is_same_v<PairHead<int, char, double>::last, double>);
static_assert(head_copy<int, double>(42) == 42);

int main() {
  PairHead<int, char, double> p{42, 1.5};
  return (first_plus_last<12, 5, 30>() == 42 &&
          FirstLast<1, 2, 42>::last == 42 && nth_v<1, 7, 42> == 42 &&
          p.a == 42 && p.b == 1.5 && head_copy<int, double>(42) == 42)
             ? 0
             : 1;
}
