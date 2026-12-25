export module semantic_defaulted_assign;

export struct Base {
  int b = 0;
  constexpr Base() = default;
  constexpr Base(const Base &) = default;
  constexpr Base(Base &&) = default;
  constexpr Base &operator=(const Base &) = default;
  constexpr Base &operator=(Base &&) = default;
  ~Base() = default;
};

export struct Item : Base {
  int v = 0;
  int arr[2] = {0, 0};
  constexpr Item() = default;
  constexpr Item(const Item &) = default;
  constexpr Item(Item &&) = default;
  constexpr Item &operator=(const Item &) = default;
  constexpr Item &operator=(Item &&) = default;
  ~Item() = default;
};

export struct RefQual {
  int x = 0;
  constexpr RefQual() = default;
  constexpr RefQual &operator=(const RefQual &) & = default;
};

export struct ConstMember {
  const int c;
  constexpr ConstMember(int v) : c(v) {}
  ConstMember &operator=(const ConstMember &) = default;
};

export int compute_sum(const Item &src);
