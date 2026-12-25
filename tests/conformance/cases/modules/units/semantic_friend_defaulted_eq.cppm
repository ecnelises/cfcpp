export module semantic_friend_defaulted_eq;

export class Point {
  int x_;
  int y_;

public:
  constexpr Point(int x, int y = 0) : x_(x), y_(y) {}
  friend bool operator==(const Point &, const Point &) = default;
};

export namespace ns {
struct Val {
  int v;
  friend bool operator==(Val, Val) = default;
};
} // namespace ns

export struct RefHolder {
  int &r;
  friend bool operator==(const RefHolder &, const RefHolder &) = default;
};
