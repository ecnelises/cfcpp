/* cf-test
purpose = "Select constrained prospective destructors by constraint subsumption."
clauses = ["class.dtor", "temp.constr.order"]
mode = "run"
result = 0
years = [20, 23, 26]
*/
#include <type_traits>

template <class T> concept Wide = sizeof(T) >= 4;
template <class T> concept VeryWide = Wide<T> && sizeof(T) >= 8;

template <class T>
struct Box {
  T v;
  ~Box() requires VeryWide<T> = delete;
  ~Box() requires Wide<T> = default;
  ~Box() = default;
};

static_assert(std::is_trivially_destructible_v<Box<char>>);
static_assert(std::is_trivially_destructible_v<Box<int>>);
static_assert(std::is_nothrow_destructible_v<Box<int>>);
static_assert(!std::is_destructible_v<Box<double>>);

template <class T>
struct RevBox {
  T v;
  ~RevBox() = default;
  ~RevBox() requires Wide<T> = default;
  ~RevBox() requires VeryWide<T> = delete;
};

static_assert(std::is_trivially_destructible_v<RevBox<char>>);
static_assert(std::is_trivially_destructible_v<RevBox<int>>);
static_assert(!std::is_destructible_v<RevBox<double>>);

int destroyed = 0;

template <class T>
struct Tracked {
  T v;
  ~Tracked() requires Wide<T> { destroyed += int(sizeof(T)); }
  ~Tracked() = default;
};

static_assert(std::is_trivially_destructible_v<Tracked<char>>);
static_assert(!std::is_trivially_destructible_v<Tracked<int>>);
static_assert(std::is_destructible_v<Tracked<int>>);

int main() {
  {
    Tracked<char> c{'a'};
    Tracked<int> i{10};
    Tracked<double> d{2.0};
    (void)c;
    (void)i;
    (void)d;
  }
  return destroyed == int(sizeof(int) + sizeof(double)) ? 0 : 1;
}
