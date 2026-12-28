export module semantic_qualified_priv;
export template<class T> class Secret {
  static constexpr int n = 3;
};
export template<class T>
concept Readable = requires { Secret<T>::n; };
