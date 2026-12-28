export module semantic_type_query;
export template<class T, int N> constexpr int extent() {
  return sizeof(T[N]) / sizeof(T);
}
export template<class T> concept Aligned =
    alignof(T &) == alignof(T) && sizeof(const T *) == sizeof(void *);
export template<class T> concept Word =
    requires { sizeof(typename T::type); } && sizeof(typename T::type) == 2;
