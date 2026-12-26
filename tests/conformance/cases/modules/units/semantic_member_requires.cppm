export module semantic_member_requires;

export template <class T> concept Wide = sizeof(T) >= 4;
export template <class T> concept VeryWide = Wide<T> && sizeof(T) >= 8;

export template <class T> struct Tagged {
  T value;
  constexpr Tagged(T v)
    requires Wide<T>
      : value(v) {}
  constexpr Tagged(T v)
    requires(!Wide<T>)
      : value(v) {}
  constexpr int bucket() const
    requires VeryWide<T>
  {
    return 3;
  }
  constexpr int bucket() const
    requires Wide<T>
  {
    return 2;
  }
  constexpr int bucket() const { return 1; }
  constexpr int only_wide() const
    requires Wide<T>
  {
    return int(value);
  }
  constexpr operator int() const
    requires Wide<T>
  {
    return int(value) + 10;
  }
};
