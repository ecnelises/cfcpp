/* cf-test
purpose = "Order constrained copy and move special members by constraint subsumption."
clauses = ["class.copy.ctor", "class.copy.assign", "temp.constr.order"]
mode = "run"
result = 0
years = [20, 23, 26]
*/
#include <type_traits>

template <class T> concept Wide = sizeof(T) >= 4;
template <class T> concept VeryWide = Wide<T> && sizeof(T) >= 8;

template <class T> struct Box {
  T v;
  constexpr Box(T x) : v(x) {}
  Box(const Box &) requires VeryWide<T> = default;
  Box(const Box &) requires Wide<T> = delete;
  Box(const Box &) = delete;
  Box &operator=(const Box &) requires VeryWide<T> = default;
  Box &operator=(const Box &) requires Wide<T> = delete;
  Box &operator=(const Box &) = delete;
};

static_assert(!std::is_copy_constructible_v<Box<char>>);
static_assert(!std::is_copy_constructible_v<Box<int>>);
static_assert(std::is_trivially_copy_constructible_v<Box<double>>);
static_assert(!std::is_copy_assignable_v<Box<char>>);
static_assert(!std::is_copy_assignable_v<Box<int>>);
static_assert(std::is_trivially_copy_assignable_v<Box<double>>);

template <class T> struct RevBox {
  T v;
  constexpr RevBox(T x) : v(x) {}
  RevBox(const RevBox &) = delete;
  RevBox(const RevBox &) requires Wide<T> = delete;
  RevBox(const RevBox &) requires VeryWide<T> = default;
  RevBox &operator=(const RevBox &) = delete;
  RevBox &operator=(const RevBox &) requires Wide<T> = delete;
  RevBox &operator=(const RevBox &) requires VeryWide<T> = default;
};

static_assert(!std::is_copy_constructible_v<RevBox<char>>);
static_assert(!std::is_copy_constructible_v<RevBox<int>>);
static_assert(std::is_trivially_copy_constructible_v<RevBox<double>>);
static_assert(!std::is_copy_assignable_v<RevBox<char>>);
static_assert(!std::is_copy_assignable_v<RevBox<int>>);
static_assert(std::is_trivially_copy_assignable_v<RevBox<double>>);

template <class T> struct MBox {
  T v;
  constexpr MBox(T x) : v(x) {}
  MBox(MBox &&) requires VeryWide<T> = default;
  MBox(MBox &&) requires Wide<T> = delete;
  MBox(MBox &&) = delete;
  MBox &operator=(MBox &&) requires VeryWide<T> = default;
  MBox &operator=(MBox &&) requires Wide<T> = delete;
  MBox &operator=(MBox &&) = delete;
};

static_assert(!std::is_move_constructible_v<MBox<char>>);
static_assert(!std::is_move_constructible_v<MBox<int>>);
static_assert(std::is_trivially_move_constructible_v<MBox<double>>);
static_assert(!std::is_move_assignable_v<MBox<char>>);
static_assert(!std::is_move_assignable_v<MBox<int>>);
static_assert(std::is_trivially_move_assignable_v<MBox<double>>);

int main() {
  Box<double> a(42.0);
  Box<double> b(a);
  Box<double> c(1.0);
  c = b;
  MBox<double> m1(10.0);
  MBox<double> m2(static_cast<MBox<double> &&>(m1));
  MBox<double> m3(0.0);
  m3 = static_cast<MBox<double> &&>(m2);
  return (c.v == 42.0 && m3.v == 10.0) ? 0 : 1;
}
