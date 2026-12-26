module;
#include <compare>
export module semantic_record_spaceship;

export struct Point {
  int x;
  int y;
  constexpr auto operator<=>(const Point &) const = default;
};

export struct WeakVal {
  int v;
  constexpr std::weak_ordering operator<=>(const WeakVal &) const = default;
};

export struct PartialVal {
  double d;
  constexpr auto operator<=>(const PartialVal &) const = default;
};

export struct FriendPoint {
  int x;
  int y;
  friend constexpr auto operator<=>(const FriendPoint &,
                                    const FriendPoint &) = default;
};
