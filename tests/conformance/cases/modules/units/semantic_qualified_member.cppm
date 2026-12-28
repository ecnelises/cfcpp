export module semantic_qualified_member;
export template<class T> struct Field {
  T x;
};
export template<class T> constexpr auto pointer() { return &Field<T>::x; }
