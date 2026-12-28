export module semantic_mapped_arg;
export template<int N> struct Tag {
  static constexpr int value = N + 1;
};
export template<int N>
concept Positive = N > 0;
export template<class T>
concept Via = Positive<T::value>;
export template<class T>
  requires Positive<4>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<Tag<3>> && true)
int choose(T value_arg) {
  return 42;
}
