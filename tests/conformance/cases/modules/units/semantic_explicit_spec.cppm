export module semantic_explicit_spec;

export template <class T> struct Box {
  T v;
};

export inline constexpr int spec_seed = 42;

template <> struct Box<int> {
  static constexpr int magic = 42;
  inline static constexpr const int *seed_ptr = &spec_seed;
  int a = 20;
  int b = 22;
  constexpr Box() = default;
  constexpr Box(int x, int y) : a(x), b(y) {}
  int sum() const;
  bool operator==(const Box &) const = default;
};

export struct BaseTag {
  int tag = 2;
};

template <> struct Box<long> : BaseTag {
  int extra = 40;
};

template <class T> struct HiddenSpec {
  T v;
};

template <> struct HiddenSpec<int> {
  int val = 42;
};

export using IntHidden = HiddenSpec<int>;
