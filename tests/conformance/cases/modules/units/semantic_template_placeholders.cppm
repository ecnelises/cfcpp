export module semantic_template_placeholders;

export template <const int *P> struct Pointers {
  static constexpr const auto *first = P, value{*P}, *const last = P;
  static constexpr auto *again = P, *copy{P};
  static constexpr auto &ref = *P;
  static constexpr decltype(auto) alias = (*P);
  static constexpr const auto &bound = *P;
  static constexpr auto *address = &value;
  static constexpr auto size = sizeof(int);
  static_assert(*address == value);
  int field = value;
  static constexpr int read() { return *address; }
  constexpr int get() const { return field + *last - value; }
};

export template <int N> struct Values {
  static constexpr decltype(auto) number = N;
  static constexpr auto twice{number * 2};
};

export template <const int *P> inline constexpr const auto *ptr = P;
export template <const int *P> inline constexpr auto &element = *P;
export template <const int *P> inline constexpr decltype(auto) reference = *P;
