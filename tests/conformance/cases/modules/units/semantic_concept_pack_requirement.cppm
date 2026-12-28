export module semantic_concept_pack_requirement;

export template<class T, template<class> concept Test> concept Apply = Test<T>;
export template<class T, template<class> concept... Cs>
concept Each = (Apply<T, Cs> && ...);
export template<class T, template<class> concept... Cs>
concept Checks = requires(T t) { { t + t } -> Each<Cs...>; };
export template<class T, template<class, int N = 4> concept... Cs>
concept Defaults = (Cs<T> && ...);
