export module semantic_mapped_conversion;
export template<class U, U N>
concept Good = N > 0;
export template<class T>
concept Via = Good<short, sizeof(T)>;
