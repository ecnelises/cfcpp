export module semantic_character_escapes;

export template<class T> constexpr auto high(T) { return '\xff'; }
export template<class T> constexpr int diff(T x) {
  return x + '\101' - '\x41' + '\'' - 39 + '\\' - 92;
}
export template<class T> constexpr int mix(T x) {
  return x + '\n' - 10 + '\t' - 9 + '\0';
}
