export module semantic_parameter_list_valueagree;
export template<int... N> struct Seq {};
export template<int... N> int f(Seq<N...>, Seq<N...>) { return (N + ... + 0); }
