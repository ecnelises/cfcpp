export module semantic_auto_negative;
export template<auto N> struct Tag { static constexpr int value = N; };
export using A = Tag<40>;
