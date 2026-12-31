export module semantic_character_zero;

export template<class T> constexpr auto nul(T) { return '\0'; }
export template<class T> constexpr T *empty() { return 0; }
export template<class T> constexpr T convert() { return '\0'; }
