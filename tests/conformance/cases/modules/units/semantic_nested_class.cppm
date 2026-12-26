export module semantic_nested_class;

export template <class T>
struct Outer {
  struct Inner {
    using value_type = T;
    static constexpr int scale = 2;
    enum class Kind : int { Basic = 1, Scaled = 2 };
    struct Leaf {
      T x;
      constexpr T get() const { return x; }
    };
    T value;
    constexpr T doubled() const { return value * 2; }
  };
  T base;
};
