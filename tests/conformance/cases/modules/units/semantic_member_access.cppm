export module semantic_member_access;

export struct Point {
  int x;
  int y;
};

export struct Rect {
  Point origin;
  Point size;
  constexpr int corner_sum() const {
    return origin.x + size.y;
  }
};

export constexpr int sum_pt(Point p) { return p.x + p.y; }
export constexpr int arrow_x(const Point *p) { return p->x; }
export constexpr int at(const int *a, int i) { return a[i]; }

export template <class T>
struct Pair {
  T first;
  T second;
};

export template <class T>
struct Wrap {
  Pair<T> pair;
  constexpr T sum() const { return pair.first + pair.second; }
  constexpr T sum_arg(const Pair<T> &other) const {
    return other.first + other.second;
  }
};

export template <class T, int N>
struct Vec {
  T data[N];
  constexpr T get(int i) const { return data[i]; }
};

export template <class T>
constexpr T pair_sum(const Pair<T> &p) {
  return p.first + p.second;
}

export template <class T>
constexpr T first_elem(const T *p) {
  return p[0];
}
