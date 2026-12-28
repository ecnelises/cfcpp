export module semantic_concept_pack;

export template<class T> concept Sized = sizeof(T) > 0;
export template<class T> concept Four = sizeof(T) == 4;
export template<class T, template<class> concept... Cs>
concept All = (Cs<T> && ...);
export template<class T, template<class> concept... Ds>
concept Forward = All<T, Ds...>;
export template<class T, template<class> concept... Cs>
concept Any = (... || Cs<T>);
export template<class T, template<class> concept... Cs>
concept WithSize = (Sized<T> && ... && Cs<T>);
export template<class T> requires Four<T> constexpr int a(T) { return 1; }
export template<class T> requires Forward<T, Sized, Four> constexpr int a(T) { return 14; }
export template<class T> requires Any<T, Sized, Four> constexpr int b(T) { return 2; }
export template<class T> requires Four<T> constexpr int b(T) { return 14; }
export template<class T> requires Four<T> constexpr int c(T) { return 3; }
export template<class T> requires WithSize<T, Four> constexpr int c(T) { return 14; }
