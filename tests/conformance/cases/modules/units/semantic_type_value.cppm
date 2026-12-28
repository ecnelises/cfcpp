export module semantic_type_value;
export template<class T> concept HasValue = requires {
  sizeof(T::value);
};
export template<class T> constexpr int size() {
  return sizeof(T::value);
}
