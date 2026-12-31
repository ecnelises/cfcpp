export module semantic_character_types;

export template<class T> constexpr auto narrow(T) { return 'A'; }
export template<class T> constexpr auto wide(T) { return L'\u03a9'; }
export template<class T> constexpr auto byte(T) { return u8'\xFF'; }
export template<class T> constexpr auto word(T) { return u'\u03a9'; }
export template<class T> constexpr auto point(T) { return U'\U0001F600'; }
