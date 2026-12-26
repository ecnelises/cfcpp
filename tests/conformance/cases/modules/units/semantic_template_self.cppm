export module semantic_template_self;

export template <class T> struct Vec2 {
  T x;
  T y;
  constexpr Vec2(T a = 0, T b = 0) : x(a), y(b) {}
  constexpr Vec2(const Vec2 &o, T k) : x(o.x * k), y(o.y * k) {}
  constexpr Vec2 operator+(const Vec2 &other) const {
    return {x + other.x, y + other.y};
  }
  constexpr Vec2 operator-(const Vec2<T> &other) const {
    return Vec2{x - other.x, y - other.y};
  }
  constexpr T dot(const Vec2 &other) const { return x * other.x + y * other.y; }
  constexpr Vec2 scaled(T k) const { return {x * k, y * k}; }
  constexpr T from_ptr(const Vec2 *p) const { return x + p->x + y + p->y; }
};

export template <class T> struct BasePair {
  T first;
  T second;
  constexpr BasePair(T a, T b) : first(a), second(b) {}
  constexpr T pair_sum() const { return first + second; }
};

export template <class T> struct DerivedPair : BasePair<T> {
  int tag;
  constexpr DerivedPair(T a, T b, int t) : BasePair<T>(a, b), tag(t) {}
  constexpr int get_tag() const { return tag; }
};
