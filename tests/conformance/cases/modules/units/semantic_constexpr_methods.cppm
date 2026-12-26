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

export template <class T> struct Wrap {
  T v;
};

template <> struct Wrap<int> {
  int v;
  constexpr int doubled() const { return v * 2; }
};
