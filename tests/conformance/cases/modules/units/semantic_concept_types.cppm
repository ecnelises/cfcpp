export module semantic_concept_types;

export template<class T> concept Sized = sizeof(T) > 0;
export template<class T, class U> concept SameSize = sizeof(T) == sizeof(U);
export template<class T> concept Indirect = Sized<T *>;
export template<class T> concept Readable = Sized<typename T::type const &>;
export template<class T> concept Data = requires(T t) {
  { t.data() } -> SameSize<const T *>;
};
export template<class T> requires Sized<T *>
constexpr int rank(T) { return 1; }
export template<class T> requires (Sized<T *> && Readable<T>)
constexpr int rank(T) { return 42; }
export template<class T> constexpr int size_in_bytes() { return sizeof(T); }
export template<class T> constexpr int width() { return size_in_bytes<const T *>(); }
