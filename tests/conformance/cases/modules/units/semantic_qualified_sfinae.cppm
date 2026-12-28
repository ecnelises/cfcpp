export module semantic_qualified_sfinae;
export template<class T> struct Box {
  static constexpr int size = sizeof(T);
};
export template<class T>
concept Has = requires { Box<T>::missing; };
export template<class T>
concept Good = requires { Box<T>::size; };
