export module semantic_constexpr_methods;

export struct Vec2 {
  int x;
  int y;
  constexpr Vec2(int a, int b) : x(a), y(b) {}
  constexpr int sum() const { return x + y; }
  constexpr int weighted(int k) const { return x * k + y; }
  static constexpr int bias() { return 2; }
  static consteval int tag() { return 10; }
  inline int diff() const { return y - x; }
};

export struct Box {
  int v;
  constexpr int value() const { return v; }
  int value();
};

int Box::value() { return v + 1; }

export struct Rect {
  int w;
  int h;
  constexpr int area() const { return w * h; }
  constexpr int twice_area() const { return area() * 2; }
  constexpr int padded(int p) const { return this->area() + bonus(p); }
  static constexpr int bonus(int p) { return p * 2; }
  static constexpr int double_bonus(int p) { return bonus(p) * 2; }
};

export template <class T> struct Wrap {
  T v;
};

template <> struct Wrap<int> {
  int v;
  constexpr int doubled() const { return v * 2; }
};
