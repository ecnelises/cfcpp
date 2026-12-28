export module semantic_bound_enum;
export enum class E { answer = 42 };
export template<class T, T V> struct Key {};
export using Answer = Key<E, E::answer>;
