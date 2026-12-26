export module semantic_special_constraints;

export template <class T> concept Wide = sizeof(T) >= 4;
export template <class T> concept VeryWide = Wide<T> && sizeof(T) >= 8;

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

export template <class T> struct MultiDtor {
  T value;
  ~MultiDtor()
    requires VeryWide<T>
  = delete;
  ~MultiDtor()
    requires Wide<T>
  = default;
  ~MultiDtor() = default;
};

export template <class T> struct SubsumedAssign {
  T value;
  SubsumedAssign &operator=(const SubsumedAssign &)
    requires VeryWide<T>
  = default;
  SubsumedAssign &operator=(const SubsumedAssign &)
    requires Wide<T>
  = delete;
  SubsumedAssign &operator=(const SubsumedAssign &) = delete;
};
