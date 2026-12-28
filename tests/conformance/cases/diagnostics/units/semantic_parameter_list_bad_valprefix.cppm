export module semantic_parameter_list_bad_valprefix;
export template<int... N> struct Seq {};
export template<int... N> int f(Seq<2, N...>) { return (N + ... + 0); }
