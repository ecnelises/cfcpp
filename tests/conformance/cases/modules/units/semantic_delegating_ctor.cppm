export module semantic_delegating_ctor;

export struct TagBase {
  int tag;
  constexpr TagBase(int t) : tag(t) {}
  constexpr int get_tag() const { return tag; }
};

export template <class T> struct Pair {
  T a;
  T b;
  constexpr Pair() : Pair(10) {}
  constexpr Pair(T v) : Pair<T>(v, v + 22) {}
  constexpr Pair(T x, T y) : a(x), b(y) {}
  constexpr T sum() const { return a + b; }
};

export template <class T> struct TaggedPair : TagBase {
  T v;
  constexpr TaggedPair() : TaggedPair{12} {}
  constexpr TaggedPair(T x) : TagBase(30), v(x) {}
  constexpr T total() const { return this->get_tag() + v; }
};
