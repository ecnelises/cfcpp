export module semantic_explicit_spec;

export template <class T> struct Box {
  T v;
};

template <> struct Box<int> {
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
