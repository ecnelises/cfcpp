export module semantic_casts;

export enum class Color : int { Red = 1, Green = 2, Blue = 3 };

export template <class T>
constexpr int type_width_v = static_cast<int>(sizeof(T));

export template <class T>
constexpr int fn_width_v = int(sizeof(T));

export template <int N>
constexpr Color color_of_v = static_cast<Color>(N);

export constexpr int green_code_v = static_cast<int>(Color::Green);

export template <class T, int N = 10>
struct Caster {
  static constexpr int width = static_cast<int>(sizeof(T));
  static constexpr int tag = int(sizeof(T)) + static_cast<int>(Color::Green);
  constexpr T from_n() const { return static_cast<T>(N); }
  constexpr T cast_arg(int x) const { return T(x) + static_cast<T>(N); }
};

export constexpr int trunc_add(double d, int b) {
  return static_cast<int>(d) + b;
}

export constexpr double ratio(int a, int b) { return double(a) / b; }

export struct Math {
  int base;
  constexpr int trunc_with(double d) const {
    return base + static_cast<int>(d);
  }
};
