export module semantic_template_lists;

export struct Point {
  int x = 2;
  int y;
};

export struct Path {
  Point ends[2];
  int length;
};

export union Choice {
  int number;
  Point point;
};

export struct Number {
  int n;
  constexpr explicit Number(int value) : n(value) {}
};

export struct Named {
  Number number;
};

export template <class T> struct Extended : T {
  using T::T;
  template <class U = T> constexpr U make(int n) const {
    U value{n};
    return value;
  }
};

export template <int N> struct Batch {
  int seed = N;
  Number first{N};
  Named named = {.number{N + 1}};
  Point point{.y = seed};
  Point rows[2] = {{.y = N}, {.x = this->seed, .y{2}}};
  Path path = {.ends{{.x = N}, {.y = N + 1}}, .length = 2};
  Choice active = {.point = {.y = N}};
  static constexpr Point origin = {.x = N, .y = 2};
  static constexpr Point table[2]{{.y = N}, {.x = N, .y = 2}};
  static constexpr auto count{2};

  constexpr Point shifted(int delta) const {
    return {.x = point.y, .y = delta};
  }
  template <class T> constexpr T copied() const {
    T result{.x = seed, .y = point.x};
    return result;
  }
  template <int M = N> constexpr Point at() const { return {.y = M}; }
};

export template <int N> union Selected {
  Point point = {.y = N};
  int unused;
  constexpr int get() const { return point.y; }
  template <class T> constexpr T as() const { return {.y = point.y}; }
  constexpr ~Selected() {}
};

export template <int N> union Tagged {
  Point point;
  int number;
  constexpr Tagged() : point{.y = N} {}
  constexpr explicit Tagged(int n) : number{n} {}
  constexpr ~Tagged() {}
};

export template <int N> struct Segment {
  Point start;
  int stops[2];
  constexpr Segment(int n) : start{.y = n}, stops{n, N} {}
  constexpr Segment() : Segment{N + 1} {}
};

export template <int N> inline constexpr Point direct{.x = N, .y{2}};
export template <int N> inline constexpr Point line[] = {N, 2, N + 1, 3};

export template <int N> constexpr Point shifted(Point p = {.y = N}) {
  return {.x = p.x, .y = p.y + 1};
}

export template <class T> constexpr int total(int n) {
  T pair = {.x = n, .y = 2};
  return pair.x + pair.y;
}

export template <class... T> constexpr Point folded(T... values) {
  return {.x = (values + ...), .y = sizeof...(values)};
}

export template <class T, int N> struct Grouped {
  T *ptr{}, first{N}, pair[2] = {first, N + 1}, *last{};
  Point from{.y = first}, to = {.x = from.y, .y = 2};
  mutable int x : 6 = 1, y : 6 = 2;
  static constexpr Point start{.x = N}, stops[] = {{.y = N}, {.y = 2}};
  static constexpr auto low = N, middle{N + 1}, high = N + 2;
  static constexpr auto left = 1L, right{2L};
};
