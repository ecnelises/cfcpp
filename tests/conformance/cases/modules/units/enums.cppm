export module enums;

export enum class Color : unsigned char { Red = 1, Green = 2, Blue = 4 };
export enum Mode { Fast = 10, Safe = 20 };
export enum class Code : int;

export struct Config {
  Color color = Color::Green;
  Mode mode = Fast;
};

export constexpr Color default_color = Color::Blue;
export int score(Color c, Mode m, Config cfg) {
  return static_cast<int>(c) + static_cast<int>(m) +
         static_cast<int>(cfg.color) + static_cast<int>(cfg.mode);
}
export int forward_code(Code *p) { return p ? 1 : 0; }
