export module semantic_deduced_enum;
export enum class Code { v = 42 };
export template<auto V> struct Tag {};
export using Named = Tag<Code::v>;
