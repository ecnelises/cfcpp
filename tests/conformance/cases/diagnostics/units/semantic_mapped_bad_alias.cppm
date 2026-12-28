export module semantic_mapped_bad_alias;
export template<class T, int> struct Tag {};
export template<class T> using Sized = Tag<T, sizeof(T)>;
export template<class T>
concept Good = sizeof(T) > 0;
export template<class T>
  requires Good<Tag<int, 5>>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Good<Sized<int>> && true)
int choose(T value_arg) {
  return 42;
}
