module;
#include <compare>
export module semantic_spaceship;

export template <class T> struct Key {
  T major = 0;
  T minor = 0;
  auto operator<=>(const Key &) const = default;
};

export template <class T> struct FriendRef {
  T value = 0;
  friend auto operator<=>(const FriendRef &, const FriendRef &) = default;
};

export template <class T> struct FriendVal {
  T value = 0;
  friend constexpr auto operator<=>(FriendVal, FriendVal) noexcept = default;
};

export template <class T> struct BaseKey {
  T tag = 0;
  auto operator<=>(const BaseKey &) const = default;
};

export template <class T> struct DerivedKey : BaseKey<T> {
  T extra = 0;
  auto operator<=>(const DerivedKey &) const = default;
};

export template <class T> struct ExplicitStrong {
  T value = 0;
  std::strong_ordering operator<=>(const ExplicitStrong &) const = default;
};

export template <class T> struct ExplicitPartial {
  T value = 0;
  std::partial_ordering operator<=>(const ExplicitPartial &) const = default;
};
