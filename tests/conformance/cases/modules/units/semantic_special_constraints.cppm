export module semantic_special_constraints;

export template <class T> struct Cell {
  T value;
  constexpr Cell &operator=(const Cell &) noexcept(sizeof(T) <= 4)
    requires(sizeof(T) <= 4)
  = default;
  constexpr Cell &operator=(const Cell &)
    requires(sizeof(T) > 4)
  = delete;
  ~Cell() noexcept(sizeof(T) <= 8)
    requires(sizeof(T) <= 8)
  = default;
  constexpr bool operator==(const Cell &) const noexcept(sizeof(T) <= 4)
    requires(sizeof(T) <= 4)
  = default;
};
