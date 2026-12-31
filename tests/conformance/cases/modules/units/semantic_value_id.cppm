export module semantic_value_id;

export template<class T, int N = sizeof(T)>
inline constexpr int width = N + 1;
template<class T> inline constexpr int width<T *, 5> = 21;
template<> inline constexpr int width<char, 2> = 31;

export template<class T> inline constexpr int doubled = width<T> * 2;
export template<class T> constexpr int select_width() {
  return width<T *, 5> + width<T, 2>;
}
export template<class T> constexpr int from_argument(T n) {
  return width<decltype(n)> + doubled<T>;
}
export template<class T> constexpr int read_width() { return *&width<T>; }
export template<class T> struct Saved { static constexpr int value = width<T>; };
