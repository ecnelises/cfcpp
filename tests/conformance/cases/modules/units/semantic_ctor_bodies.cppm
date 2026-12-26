export module semantic_ctor_bodies;

export template <class T> struct Bounded {
  T val{};
  int adjustments{};
  constexpr Bounded(T v, T hi) : val(v), adjustments(0) {
    if (val > hi) {
      val = hi;
      ++adjustments;
    }
    if (val < 0) {
      val = 0;
      ++adjustments;
    }
  }
  constexpr Bounded(T v) : Bounded(v, 20) {
    val *= 2;
    ++adjustments;
  }
  constexpr void add(T d) { val += d; }
  constexpr Bounded(T a, T b, bool bump) : val(a) {
    T extra = b;
    if (bump)
      extra += 2;
    this->add(extra);
    ++adjustments;
  }
  constexpr T get() const { return val; }
  constexpr int adj() const { return adjustments; }
};
