export module semantic_concept_return_class;
export template<class T> struct Box { T cell; };
export template<class T, class U> concept Match = sizeof(T) == sizeof(U);
export template<class T> concept Reader = requires(T t) {
  { t.get() } -> Match<Box<T>>;
};
