export module reflect_special_members;

export struct Agg {
  int x = 7;
};
export struct Base {
  int bx;
  constexpr Base(int x) : bx(x) {}
};
export struct ExplicitVal {
  int x;
  explicit constexpr ExplicitVal(int v) noexcept : x(v) {}
};
export struct Derived : Base {
  int y;
  constexpr Derived(int x, int y) : Base(x), y(y) {}
  int sum() const noexcept;
};
int Derived::sum() const noexcept { return bx + y; }
export template <class T> struct Box {
  T v;
};
