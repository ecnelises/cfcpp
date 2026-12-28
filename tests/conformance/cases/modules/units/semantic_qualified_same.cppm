export module semantic_qualified_same;
export template<class T> struct Info {
  static constexpr int n = sizeof(T);
};
export template<class T>
  requires(Info<T>::n > 1)
constexpr int test(T) {
  return 40;
}
export template<class T>
  requires(Info<T>::n == 1)
constexpr int test(T) {
  return 2;
}
