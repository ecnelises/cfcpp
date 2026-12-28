export module semantic_local_decay;
export template<class T> using Row = T[16];
export template<class T> concept Adjusted = requires(Row<T> a) {
  requires sizeof(a) == sizeof(T *);
};
