export module semantic_qualified_fold;
export template<class T> struct Field {
  T x;
};
export template<class... T> constexpr int sizes() {
  return (0 + ... + sizeof(Field<T>));
}
