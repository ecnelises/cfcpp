export module nonintegral;

export enum class Level : int { Low = 10, High = 30 };

export template <double X = 1.5, double Y = X + 0.5> struct Pair {
  double sum = X + Y;
};

export template <Level L = Level::Low> struct Badge {
  Level level = L;
};

export template <decltype(nullptr) P = nullptr> struct NullTag {
  bool is_null = (P == nullptr);
};

export using HighBadge = Badge<Level::High>;
export using DefaultNull = NullTag<>;
export using PosZero = Pair<+0.0, 0.0>;
export using NegZero = Pair<-0.0, 0.0>;
