export module semantic_deduced_specialization;
export template<auto N> struct Tag { int x; };
template<> struct Tag<42> { int answer; };
