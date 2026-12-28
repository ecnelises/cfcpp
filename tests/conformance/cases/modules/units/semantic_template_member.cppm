export module semantic_template_member;
export template<class T> struct Wrap {
  using type = T;
};
export template<class T> concept Names = requires {
  typename Wrap<T>::type;
};
export template<class T> concept HasSize = requires {
  sizeof(typename Wrap<T>::type);
};
export template<class T> constexpr int width() {
  return sizeof(typename Wrap<T>::type);
}
