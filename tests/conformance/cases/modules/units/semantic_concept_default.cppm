export module semantic_concept_default;

export template<class T> concept Wide = sizeof(T) >= 4;
export template<class T> concept Eight = Wide<T> && sizeof(T) == 8;
export template<class T, template<class> concept P = Wide,
                template<class> concept Check = P>
concept Width = Check<T>;
export template<class T> requires Width<T>
constexpr int rank(T) { return 2; }
export template<class T> requires Eight<T>
constexpr int rank(T) { return 40; }
