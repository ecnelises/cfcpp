/* cf-test
purpose = "Support floating-point, enum, and nullptr_t constant template arguments and expressions"
clauses = ["temp.arg.nontype", "temp.param"]
mode = "run"
result = 42
*/
enum class Kind : int { Base = 10, Bonus = 32 };

template <double X = 1.5, double Y = X + 0.5> struct Scale {
  double value = X + Y;
};

template <Kind K = Kind::Base> struct Tag {
  Kind value = K;
};

template <decltype(nullptr) P = nullptr> struct Empty {
  decltype(nullptr) ptr = P;
};

template <double V> constexpr double get_value() { return V; }

int main() {
  static_assert(get_value<+0.0>() == get_value<-0.0>());
  Scale<> s{};
  Tag<> t{};
  Tag<Kind::Bonus> b{};
  Empty<> e{};
  if (e.ptr != nullptr)
    return 1;
  // (1.5 + 2.0) = 3.5 -> 2 * 3.5 = 7; + 10 + 32 - 7 = 42
  return static_cast<int>(s.value * 2.0) + static_cast<int>(t.value) +
         static_cast<int>(b.value) - 7;
}
