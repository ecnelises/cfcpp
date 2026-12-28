export module semantic_qualified_query;
export template<class T> struct Field {
  T x;
};
export template<class T> constexpr int width() { return sizeof(Field<T>::x); }
