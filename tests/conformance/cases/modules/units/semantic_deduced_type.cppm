export module semantic_deduced_type;
export template<auto N> struct Tag {};
export using A = Tag<42>;
export using U = Tag<42u>;
export using D = Tag<42.0>;
export using B = Tag<true>;
export using Null = Tag<nullptr>;
