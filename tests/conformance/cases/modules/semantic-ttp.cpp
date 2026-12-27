/* cf-test
purpose = "Import template template parameters with fixed, empty and forwarded packs"
clauses = ["module.interface", "temp.param", "temp.arg.template", "temp.variadic"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_ttp.cppm"]
*/
#include <type_traits>
import semantic_ttp;

static_assert(std::is_same_v<Wrap<Box, int>, Box<int>>);
static_assert(Rebind<Box, int>{{42}}.get() == 42);
static_assert(unwrap(Box<int>{42}) == 42);

static_assert(std::is_same_v<Empty<Types>, Types<>>);
static_assert(std::is_same_v<Triple<Types, short>, Types<short, long, short>>);
static_assert(std::is_same_v<Sequence<Values, 40>, Values<40, 41, 42>>);
using G = Group<Tagged, char, 41>;
static_assert(std::is_same_v<decltype(G{}.empty), Tagged<char>>);
static_assert(std::is_same_v<decltype(G{}.pair), Tagged<char, 41, 42>>);
static_assert(std::is_same_v<Forward<Types>, Types<>>);
static_assert(std::is_same_v<Forward<Types, char, int>, Types<char, int>>);
static_assert(std::is_same_v<Prepend<Values>, Values<1>>);
static_assert(std::is_same_v<Prepend<Values, 2, 3>, Values<1, 2, 3>>);
using B = Batch<Tagged, int, 7, 9>;
static_assert(std::is_same_v<decltype(B{}.data), Tagged<int, 7, 9>>);
static_assert(std::is_same_v<Pointers<Types>, Types<>>);
static_assert(std::is_same_v<Pointers<Types, int, char>,
                             Types<const int*, const char*, int&, char&>>);
static_assert(std::is_same_v<Neighbors<Values>, Values<0>>);
static_assert(std::is_same_v<Neighbors<Values, 2, 4>, Values<1, 3, 0, 3, 5>>);
using A = Adjusted<Tagged, int, 20, 21>;
static_assert(std::is_same_v<decltype(A{}.values), Tagged<const int*, 40, 42>>);

static_assert(std::is_same_v<Boxes<Types, int, char>,
                             Types<Box<int>, Box<char>>>);
static_assert(std::is_same_v<One<Types, long>, Types<Box<long>>>);

static_assert(std::is_same_v<Apply<Wrapper, Box, int>, Wrapper<Box, int>>);
static_assert(std::is_same_v<WithDefault<Pair, int>, Pair<int, int*>>);
static_assert(std::is_same_v<Counts<Count>, Count<20, 22>>);
static_assert(std::is_same_v<Offset<Count, 40>, Count<40, 42>>);
static_assert(std::is_same_v<Pair<int>, Pair<int, short>>);

int main() {
  Apply<Wrapper, Box, int> x{{42}};
  if (x.data.value != 42)
    return 2;
  Rebind<Box, int> r{{42}};
  return (r.get() == 42 && unwrap(r.inner) == 42) ? 0 : 1;
}

static_assert(std::is_same_v<OuterType<long, Pair>, Pair<int, const long*>>);
static_assert(std::is_same_v<OuterValue<40, Count>, Count<2, 42>>);
static_assert(std::is_same_v<Checked<Count, 42>, Count<1, 42>>);

// The receiving template's own defaults govern its use of the forwarded F.
static_assert(std::is_same_v<DeepType<long, WrapPair, Pair>, Pair<int, long>>);
static_assert(std::is_same_v<DeepValue<4, WrapCount, Count>, Count<2, 6>>);
template <int L, int I>
concept Accepted = requires { typename Above<L, Count, I>; };
static_assert(Accepted<41, 41>);
static_assert(!Accepted<42, 41>);
static_assert(!Accepted<43, 41>);
static_assert(std::is_same_v<Above<41, Count, 41>, Count<41, 42>>);
