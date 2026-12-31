export module semantic_construct_list;

export template<class T> struct CountPair {
  T first;
  T second;
  constexpr T sum() const { return first + second; }
};
export template<class T> constexpr int total(T n) {
  return CountPair<T>{n, 2}.sum();
}
export template<class T> constexpr int named(T n) {
  return CountPair<T>{.first = n, .second{2}}.sum();
}
export template<class T> constexpr int nested(T n) {
  return CountPair<CountPair<T>>{{n, 1}, {2, 3}}.second.sum();
}
export template<class T> constexpr int dependent(T n) {
  return typename T::number{n.value} + 2;
}
