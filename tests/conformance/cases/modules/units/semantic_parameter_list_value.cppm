export module semantic_parameter_list_value;
export template<int... N> struct Seq {};
export template<int... N> int f(Seq<N...>) { return (N + ... + 0); }
