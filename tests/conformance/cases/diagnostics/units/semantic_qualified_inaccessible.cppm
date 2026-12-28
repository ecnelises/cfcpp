export module semantic_qualified_inaccessible;
export template<class T> class Secret {
  static constexpr int n = 3;
};
export template<class T>
concept Readable = requires { Secret<T>::n; };
export template<class T>
  requires Readable<T>
constexpr int read() {
  return 42;
}
