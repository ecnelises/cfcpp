export module semantic_parameter_list_bad_valsize;
export template<int... N> struct Seq {};
export template<int... N> int f(Seq<N...>, Seq<N...>) { return (N + ... + 0); }
