namespace empty {}
namespace api {
using Index = int;
struct Key {
  Index value;
};
template<class T> struct Box {
  T item;
};
enum class Mode { one = 1 };
inline int offset = 2;
inline constexpr int eval(Index i) { return i; }
inline constexpr int eval(Key k) { return k.value; }
inline namespace v1 {
template<class T> constexpr T get(Box<T> b) { return b.item; }
} // namespace v1
int hidden();
} // namespace api
