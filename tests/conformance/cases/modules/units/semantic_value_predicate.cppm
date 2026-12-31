export module semantic_value_predicate;

export template<class T> inline constexpr bool large = sizeof(T) >= 4;
export template<class T> concept Wide = large<T>;
export template<class T> requires large<T>
constexpr int large_only(T) { return 42; }
export template<class T> constexpr int choose() {
  if constexpr (large<T>)
    return 42;
  else
    return 7;
}
export template<class T> constexpr int paired() requires Wide<T> {
  return choose<T>();
}
