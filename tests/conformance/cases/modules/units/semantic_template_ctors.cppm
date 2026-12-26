export module semantic_template_ctors;

export struct Base {
  int a = 0;
  constexpr Base() = default;
  constexpr explicit Base(int x) noexcept : a(x) {}
};

export template <class T, int Bias = 0>
struct Box {
  T v;
  int tag = 7;
  constexpr Box() = default;
  constexpr explicit Box(T x) noexcept : v(x + Bias) {}
  constexpr Box(T x, int t) noexcept : v(x), tag(t) {}
  constexpr T get() const { return v; }
  constexpr int get_tag() const { return tag; }
};

export template <class T>
struct NonCopy {
  T v;
  constexpr NonCopy(T x) noexcept : v(x) {}
  NonCopy(const NonCopy &) = delete;
  NonCopy(NonCopy &&) = default;
  constexpr T get() const { return v; }
};

export template <class T>
struct Derived : Base {
  T v;
  constexpr Derived(int a, T b) : Base(a + 1), v(b) {}
  constexpr T get_v() const { return v; }
};

export template <class B, class T>
struct Wrap : B {
  T v;
  constexpr Wrap(int a, T b) : B(a), v(b) {}
  constexpr T get_v() const { return v; }
};
