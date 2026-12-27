export module exposure_bindings;
static int n = 9;
static constexpr int mask = 63;
namespace { struct Hidden {}; }
namespace detail {
struct Hidden { int n; };
static constexpr int step = 2;
}

template <class X, class Y> struct Pair { X first; Y second; };
export template <class Hidden, class U = Pair<Hidden, detail::Hidden>>
struct Visible { U data; };
export template <int N = mask> struct Limit { static constexpr int value = N; };
export template <int N = ::mask> struct Global { static constexpr int value = N; };
export template <int N = detail::step> struct Step { static constexpr int value = N; };

export template <class T> inline int adjusted(T value) {
  return (value + detail::step) & ::mask;
}

export template <class T> inline int via_param(T n) { return n & mask; }
export template <class T> inline int via_lambda(T value) {
  return [](int n) { return n; }(value);
}
export template <class T> inline int via_local(T value) {
  int n = value;
  return n;
}
export template <class T> inline int via_capture(T value) {
  return [n = value]() { return n; }();
}
export template <class T> concept Addable = requires(T n) { n + 1; };
