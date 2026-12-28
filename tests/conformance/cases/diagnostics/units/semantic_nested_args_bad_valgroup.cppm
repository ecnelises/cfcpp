export module semantic_nested_args_bad_valgroup;
export template<class... U> struct List {};
export template<int... I> struct Seq {};
export template<int... N> int f(List<Seq<N>...>) { return (N + ... + 0); }
