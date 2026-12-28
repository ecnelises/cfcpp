export module semantic_auto_argument;
export template<auto N> struct Tag { static constexpr int value = N; };
export using A = Tag<40>;
export using B = Tag<2u>;
